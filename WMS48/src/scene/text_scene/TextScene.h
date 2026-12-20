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

private:
    void changeTxt(String _new);
    std::vector<String> splitLinesFast(const String& text);

private:
    String txt;
    std::vector<String> txts;
    uint8_t font_size;
    String font_name;

    bool changed;
};
#endif