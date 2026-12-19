#include "TextScene.h"

TextScene::TextScene(FontManager &font_mgr)
    : Scene(SceneIDs::TEXT_SCENE, font_mgr)
{
}

TextScene::~TextScene()
{
}

void TextScene::setup()
{
    changeTxt("Text Scene");
}

void TextScene::onEnter()
{
}

void TextScene::onExit()
{
}

void TextScene::update(float deltaTime)
{
    if (changed)
    {
        changed = false;

      
    }
}

void TextScene::draw(Graphics &g)
{

    g.clear();

    g.drawText(0, 10, txt, 1, 32);
    
}

void TextScene::onCommand(uint8_t op_code, ByteReader *br)
{
    // Serial.println("ONCOMMAND WORKING...");

    switch (op_code)
    {
    case BLE_CMD_SCENE::OP_SET_TEXT:
        br->string(txt, br->size - 1);
        changed = true;
        break;

    default:
        break;
    }
}

void TextScene::changeTxt(String _new)
{
    changed = true;
    txt = _new;
}
