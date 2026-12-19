#ifndef TEXT_SCENE_H
#define TEXT_SCENE_H

#include "scene/Scene.h"
#include "ByteReader.h"
#include "BLE/Protocol.h"
#include <Arduino.h>

class TextScene : public Scene
{
public:
    TextScene(FontManager& font_mgr);
    ~TextScene() override;

    virtual void setup();

    virtual void onEnter();
    virtual void onExit();
    
    virtual void update(float deltaTime);
    virtual void draw(Graphics& g);

    virtual void onCommand(uint8_t op_code, ByteReader* br);

protected:
    void changeTxt(String _new);

private:
    String txt;
    std::vector<String> txts;
    bool changed;
};
#endif