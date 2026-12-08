#ifndef PONG_SAVER_SCENE_H
#define PONG_SAVER_SCENE_H

#include "scene/Scene.h"
#include "TextAnimator.h"
#include "ByteReader.h"
#include "BLE/Protocol.h"
#include <Arduino.h>

class PongSaverScene : public Scene
{
public:
    PongSaverScene(FontManager& font_mgr);
    ~PongSaverScene() override;

    virtual void setup();

    virtual void onEnter();
    virtual void onExit();
    
    virtual void update(float deltaTime);
    virtual void draw(Graphics& g);

    virtual void onCommand(const uint8_t* data, size_t n);
private:
    TextAnimator animator;
};
#endif