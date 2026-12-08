#include "PongSaverScene.h"

PongSaverScene::PongSaverScene(FontManager& font_mgr)
    : Scene(SceneIDs::PONG_SAVER_SCENE, font_mgr)
{
    animator.text_settings.text = "<3";
    animator.text_settings.font = &font_mgr.getFont(FONT_NATALIA);
    animator.anim_settings.animation_mode = AnimMode::PING_PONG_INSIDE;
}

PongSaverScene::~PongSaverScene()
{
}

void PongSaverScene::setup()
{
    short int xrand = random(17, 26);
    short int yrand = random(17, 26);
    short int xneg = random(-10, 10) > 0 ? 1 : -1;
    short int yneg = random(-10, 10) > 0 ? 1 : -1;

    animator.anim_settings.speed_x = xrand * xneg;
    animator.anim_settings.speed_y = yrand * yneg;
    animator.anim_settings.start_pos_x = 15;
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
}

void PongSaverScene::draw(Graphics &g)
{
    animator.draw(g);
}

void PongSaverScene::onCommand(const uint8_t* data, size_t n)
{
    ByteReader r(data, n);
    uint8_t op;
    if(!r.u8(op)) return;

    switch (op)
    {
    case BLE_CMD_SCENE::OP_UPDATE_VALUES:
        int8_t v;
        if(r.i8(v))
        {
            speed_y = v;
            setup();
            onEnter();
        }
        r.skip(n-2);
        break;

    default:
        break;
    }
}
