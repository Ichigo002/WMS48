#ifndef PROTOCOL_H
#define PROTOCOL_H

/*----------------------------------------------------------------
|                                                                |
|    The whole BLE protocol required to communicate.             |
|    It should be identical on both side: server and client      |
|                                                                |
------------------------------------------------------------------*/

namespace BLE_UUIDs
{
    constexpr const char* WMS_SERVICE = "1c7bfa9a-e1cb-4537-afcb-7720637cd505";

    /* DATA TYPE: uint8_t (255)*/
    constexpr const char* SCENE_INDEX_CHAR = "ca6978b1-f7e3-421f-94bc-74fae22d92f2"; // WRITE & READ current scene index

    /* DATA TYPE: byte array (command OP)*/
    constexpr const char* COMMAND_SCENE_CHAR = "b2e76ce4-8868-4862-9b7e-88ec99b4798e"; // WRITE commands to current scene
    /* DATA TYPE: byte array (command OP)*/
    constexpr const char* COMMAND_CHAR = "5d6fa55f-d1bd-4f9c-bae9-598ba3df44fe"; // WRITE commands to general use
    
    constexpr const char* RESPONSE_CHAR = "b123c315-1d13-4794-a638-749d6a4ee644"; // READ, respond of command_Char
    constexpr const char* EVENT_CHAR = "48a9f150-92ae-44b1-b3a6-baa1c0530e6a"; // NOTIFY & READ to client

    /*DATA TYPE: 4 bytes (uint32_t)*/
    constexpr const char* UNIX_TIME_CHAR = "9a3fa590-b5da-4368-bbb5-41c680a2051e";
};

enum SceneIDs // cannot be negative <0
{
    TEXT_SCENE = 1,
    WELCOME_SCENE = 2,
    PONG_SAVER_SCENE = 3,
};


namespace BLE_CMD_SCENE {
    /*
    NAME: Set only raw text.
    BODY:
        1. int - opcode
        2. string
    */
    constexpr const uint8_t OP_SET_TEXT = 0x01;

    /*
    NAME: Change font size
    BODY:
        1. int - opcode
        2. int - font size [0x01 = 1pt, 0x02 = 2pt, 0x03 = 3pt, 0x04 = 4pt]
    */
    constexpr const uint8_t OP_CHANGE_FONT_SIZE = 0x02;

    /*
    NAME: Change font size
    BODY:
        1. int - opcode
        2. int - font [0x01 = monospacce, 0x02 = sans serif]
    */
    constexpr const uint8_t OP_CHANGE_FONT = 0x03;

    //make here below

    /*
    NAME: Change the brightness level
    BODY:
        1. int - opcode
        2. int - level of brightnes [0-32]
    */
    constexpr const uint8_t OP_CHG_BRIGHTNESS = 0x04;

    /*
    NAME: Start or stop Animation
    BODY:
        1. int - opcode
        2. int - status [0x01 - off, 0x02 - on]
    */
    constexpr const uint8_t OP_SET_ANIM_STATUS = 0x05;

    /*
    NAME: set speed of animation
    BODY:
        1. int - opcode
        2. int - speed value
    */
    constexpr const uint8_t OP_SET_ANIM_SPEED = 0x06;
}

#endif