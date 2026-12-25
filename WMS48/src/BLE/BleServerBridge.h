#ifndef BLE_SERVICE_H
#define BLE_SERVICE_H

#include <BLEDevice.h>
#include <BLEUtils.h>
#include <BLEServer.h>
#include <functional>
#include <esp_gap_ble_api.h>

struct Characteristics
{
    BLECharacteristic *scene_index;
    BLECharacteristic *command_scene;
    BLECharacteristic *command;
    BLECharacteristic *response;
    BLECharacteristic *event;
    BLECharacteristic *unix_time;
};

/*
BleServer Bridge is a bridge between smartphone (client) and this esp32 (server). It creates BLE connection
and forwards all callbacks.

REMEMBER! All Events should be assigned before calling begin(...) method, any changes to event methods won't be applied.

*/
class BleServerBridge
{
public:
    BleServerBridge(/* args */);
    ~BleServerBridge();

    void begin(char *device_name);

    // (const raw data, size);
    std::function<void(const uint8_t *, size_t)> onWriteSceneIndex;
    std::function<void(BLECharacteristic *)> onReadSceneIndex;

    std::function<void(const uint8_t *, size_t)> onWriteCommandScene;
    std::function<void(const uint8_t *, size_t)> onWriteCommand;

    std::function<void(const uint8_t *, size_t)> onWriteUnixTime;
    std::function<void(BLECharacteristic *)> onReadUnixTime;

    std::function<void()> onConnectEvent;
    std::function<void()> OnDisconnectEvent;

    // group of all characteristics in BLE connection.
    Characteristics chars;

private:
    void CreateCharacteristics(BLEService *pService);
    void setCharacteristicsCallbacks();

    class CharsSceneIndexCb : public BLECharacteristicCallbacks
    {
    public:
        std::function<void(const uint8_t *, size_t)> onWriteCb;
        std::function<void(BLECharacteristic *)> onReadCb;

        void onWrite(BLECharacteristic *pCharacteristic) override
        {
            if (onWriteCb)
                onWriteCb(pCharacteristic->getData(), pCharacteristic->getLength());
        }

        void onRead(BLECharacteristic *pCharacteristic) override
        {

            if (onReadCb)
                onReadCb(pCharacteristic);
        }
    };

    class CharsCommandSceneCb : public BLECharacteristicCallbacks
    {
    public:
        std::function<void(const uint8_t *, size_t)> onWriteCb;

        void onWrite(BLECharacteristic *pCharacteristic) override
        {
            if (onWriteCb)
                onWriteCb(pCharacteristic->getData(), pCharacteristic->getLength());
        }
    };

    class CharsCommandCb : public BLECharacteristicCallbacks
    {
    public:
        std::function<void(const uint8_t *, size_t)> onWriteCb;

        void onWrite(BLECharacteristic *pCharacteristic) override
        {
            if (onWriteCb)
                onWriteCb(pCharacteristic->getData(), pCharacteristic->getLength());
        }
    };

    class CharsUnixTimeCb : public BLECharacteristicCallbacks
    {
    public:
        std::function<void(const uint8_t *, size_t)> onWriteCb;
        std::function<void(BLECharacteristic *)> onReadCb;

        void onWrite(BLECharacteristic *pCharacteristic) override
        {
            if (onWriteCb)
                onWriteCb(pCharacteristic->getData(), pCharacteristic->getLength());
        }

        void onRead(BLECharacteristic *pCharacteristic) override
        {
            if (onReadCb)
                onReadCb(pCharacteristic);
        }
    };
};

class ServerCb : public BLEServerCallbacks
{
public:
    std::function<void()> onConnectCb;
    std::function<void()> OnDisconnectCb;

    void onConnect(BLEServer *server, esp_ble_gatts_cb_param_t *param)
    {
        if (onConnectCb)
            onConnectCb();

        // interval min/max (x1.25 ms), latency, timeout (x10 ms)
        server->updateConnParams(param->connect.remote_bda, 0x06, 0x0C, 0, 400);

        // Data Length Extension: up to 251 bytes per radio packet
        esp_ble_gap_set_pkt_data_len(param->connect.remote_bda, 251);
    }

    void onDisconnect(BLEServer *server)
    {
        if (OnDisconnectCb)
            OnDisconnectCb();
        server->startAdvertising();
    }
};

#endif