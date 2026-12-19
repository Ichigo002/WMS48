#include "PongSaverScene.h"

PongSaverScene::PongSaverScene(FontManager& font_mgr)
    : Scene(SceneIDs::PONG_SAVER_SCENE, font_mgr)
{
    txt = "<3";
    animator.text_settings.font = &font_mgr.getFont(FONT_NATALIA);
    animator.anim_settings.animation_mode = AnimMode::PING_PONG_INSIDE;
    refresh_cmd = false;
}

PongSaverScene::~PongSaverScene()
{
}

void PongSaverScene::setup()
{
    animator.text_settings.text = txt;

    short int xrand = random(17, 26);
    short int yrand = random(17, 26);
    short int xneg = random(-10, 10) > 0 ? 1 : -1;
    short int yneg = random(-10, 10) > 0 ? 1 : -1;

    animator.anim_settings.speed_x = xrand * xneg;
    animator.anim_settings.speed_y = yrand * yneg;
    animator.anim_settings.start_pos_x = 10;
    animator.anim_settings.start_pos_y = 15;
}

void PongSaverScene::onEnter()
{
    animator.start();
}

void PongSaverScene::onExit()
{
    animator.stop();
}

void PongSaverScene::update(float deltaTime)
{
    animator.update(deltaTime);

    if(refresh_cmd)
    {
        refresh_cmd = false;
        onExit();
        setup();
        onEnter();
    }
}

void PongSaverScene::draw(Graphics &g)
{
    animator.draw(g);
}

void PongSaverScene::onCommand(uint8_t op_code, ByteReader* br)
{
    Serial.println("ONCOMMAND WORKING...");

    switch (op_code)
    {
    case BLE_CMD_SCENE::OP_SET_TEXT:
        br->string(txt, br->size - 1);
        Serial.println(txt);
        refresh_cmd = true;
        break;
    default:
        break;
    }

    refresh_cmd = true;
}
