#include "BleServerBridge.h"
#include "Protocol.h"


#include <Arduino.h>

BleServerBridge::BleServerBridge(/* args */)
{
}

BleServerBridge::~BleServerBridge()
{
}

void BleServerBridge::begin(char *device_name)
{
    BLEDevice::init(device_name);
    BLEDevice::setMTU(517);   // max MTU we accept

    BLEServer *pServer = BLEDevice::createServer();

    ServerCb* servcb = new ServerCb();
    servcb->onConnectCb = onConnectEvent;
    servcb->OnDisconnectCb = OnDisconnectEvent;
    pServer->setCallbacks(servcb);

    /* BUILDING SERVICE */
    BLEService *pService = pServer->createService(BLE_UUIDs::WMS_SERVICE);
    CreateCharacteristics(pService);
    setCharacteristicsCallbacks();
    pService->start();

    /* Advertising */
    BLEAdvertising *pAdvertising = BLEDevice::getAdvertising();
    pAdvertising->addServiceUUID(BLE_UUIDs::WMS_SERVICE);
    pAdvertising->setScanResponse(true);
    pAdvertising->setMinPreferred(0x06);  // 7.5 ms
    pAdvertising->setMaxPreferred(0x0C);  // 15 ms

    BLEDevice::startAdvertising();
}

void BleServerBridge::CreateCharacteristics(BLEService* pService)
{
    chars.command =
        pService->createCharacteristic(BLE_UUIDs::COMMAND_CHAR, BLECharacteristic::PROPERTY_WRITE);

    chars.command_scene =
        pService->createCharacteristic(BLE_UUIDs::COMMAND_SCENE_CHAR, BLECharacteristic::PROPERTY_WRITE);

    chars.event =
        pService->createCharacteristic(BLE_UUIDs::EVENT_CHAR, BLECharacteristic::PROPERTY_NOTIFY | BLECharacteristic::PROPERTY_READ);

    chars.response =
        pService->createCharacteristic(BLE_UUIDs::RESPONSE_CHAR, BLECharacteristic::PROPERTY_READ);

    chars.scene_index =
        pService->createCharacteristic(BLE_UUIDs::SCENE_INDEX_CHAR, BLECharacteristic::PROPERTY_WRITE | BLECharacteristic::PROPERTY_READ);

    chars.unix_time =
        pService->createCharacteristic(BLE_UUIDs::UNIX_TIME_CHAR, BLECharacteristic::PROPERTY_WRITE | BLECharacteristic::PROPERTY_READ);

}

void BleServerBridge::setCharacteristicsCallbacks()
{
    CharsCommandCb* c = new CharsCommandCb();
    c->onWriteCb = onWriteCommand;
    chars.command->setCallbacks(c);

    CharsCommandSceneCb* cs = new CharsCommandSceneCb();
    cs->onWriteCb = onWriteCommandScene;
    chars.command_scene->setCallbacks(cs);

    CharsSceneIndexCb* i = new CharsSceneIndexCb();
    i->onWriteCb = onWriteSceneIndex;
    i->onReadCb = onReadSceneIndex;
    chars.scene_index->setCallbacks(i);

    CharsUnixTimeCb* t = new CharsUnixTimeCb();
    t->onReadCb = onReadUnixTime;
    t->onWriteCb = onWriteUnixTime;
    chars.unix_time->setCallbacks(t);
}
