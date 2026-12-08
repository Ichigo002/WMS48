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
    animator.anim_settings.speed_x = 15;
    animator.anim_settings.speed_y = -20;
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
    
}
