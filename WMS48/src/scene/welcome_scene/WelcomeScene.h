#ifndef WELCOME_SCENE_H
#define WELCOME_SCENE_H

#include "scene/SceneManager.h"
#include "TextAnimator.h"

class WelcomeScene : public Scene
{
public:
    WelcomeScene(FontManager& font_mgr);
    ~WelcomeScene() override;

    virtual void setup();

    virtual void onEnter();
    virtual void onExit();
    
    virtual void update(float deltaTime);
    virtual void draw(Graphics& g);

    virtual void onCommand(uint8_t op_code, ByteReader* br);

private:
    TextAnimator a[4];
    const uint8_t asize = 4;

    int anim_speed = -28;
};
#endif