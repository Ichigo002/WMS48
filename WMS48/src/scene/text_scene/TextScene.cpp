#include "TextScene.h"
#include <cstring>

TextScene::TextScene(FontManager &font_mgr)
    : Scene(SceneIDs::TEXT_SCENE, font_mgr)
{
    brightness = 32;
    speed = 0;
    txt = "";
    changed = true;
    start_anim = false;
    font_size = 1;
    font_name = FONT_NATALIA;

    for (size_t i = 0; i < 4; i++)
    {
        anim[i].text_settings.text = "";
        anim[i].anim_settings.animation_mode = AnimMode::LOOP;
    }
    
}

TextScene::~TextScene()
{
}

void TextScene::setup()
{
}

void TextScene::onEnter()
{
    for (size_t i = 0; i < 4; i++)
    {
        anim[i].start();
    }
}

void TextScene::onExit()
{
    for (size_t i = 0; i < 4; i++)
    {
        anim[i].stop();
    }
}

std::vector<String> TextScene::splitLinesFast(const String &text)
{
    const char *start = text.c_str();
    const size_t totalLen = text.length();

    // 1. Count '\n' to reserve once (avoids vector reallocations + copies)
    size_t lineCount = 1;
    const char *scan = start;
    const char *end = start + totalLen;
    while (scan < end)
    {
        const char *nl = static_cast<const char *>(std::memchr(scan, '\n', static_cast<size_t>(end - scan)));
        if (!nl)
            break;
        ++lineCount;
        scan = nl + 1;
    }

    std::vector<String> lines;
    lines.reserve(lineCount);

    // 2. Slice directly into pre-reserved String objects (no substring() copy)
    scan = start;
    while (scan < end)
    {
        const char *nl = static_cast<const char *>(std::memchr(scan, '\n', static_cast<size_t>(end - scan)));
        const char *lineEnd = nl ? nl : end;

        size_t len = static_cast<size_t>(lineEnd - scan);
        if (len > 0 && scan[len - 1] == '\r')
        {
            --len; // strip CRLF without allocating/mutating a String
        }

        String line;
        if (len > 0 && line.reserve(len))
        {
            // Arduino String doesn't always expose (ptr, len) ctor across cores;
            // reserve + concat avoids growth reallocations.
            line.concat(scan, len);
        }
        else if (len == 0)
        {
            // empty line
        }
        else
        {
            // fallback if reserve() fails on low-RAM targets
            for (size_t i = 0; i < len; ++i)
                line += scan[i];
        }

        lines.emplace_back(std::move(line));

        if (!nl)
            break;
        scan = nl + 1;
    }

    // Preserve trailing empty line if input ended with '\n'
    if (totalLen > 0 && start[totalLen - 1] == '\n')
    {
        lines.emplace_back();
    }

    return lines;
}

void TextScene::update(float deltaTime)
{
    if (changed)
    {
        changed = false;

        txts.clear();

        String tmp = "";
        tmp.reserve(txt.length());
        for (size_t i = 0; i < txt.length(); i++)
        {
            if (txt[i] != '\n')
            {
                tmp += txt[i];
            }
            else
            {
                txts.push_back(tmp);
                tmp = "";
            }
        }
        txts.push_back(tmp);

        for (size_t i = 0; i < 4; i++)
        {
            if (i >= txts.size())
                break;

            anim[i].text_settings.text = txts[i];
        }


        int height = 0;

        for (size_t i = 0; i < 4; i++)
        {
            anim[i].anim_settings.start_pos_y = height;

            if(start_anim)
                anim[i].anim_settings.start_pos_x = WIDTH;
            else
                anim[i].anim_settings.start_pos_x = 0;

            if (i >= txts.size())
                anim[i].stop();
            else
            {
                height += (font_mgr.getFont(font_name).getTextHeight(txts[i])) * font_size + 1;
                if (anim[i].isAnimationStopped())
                    anim[i].start();
            }

            anim[i].text_settings.brightness = brightness;
            anim[i].text_settings.font = &font_mgr.getFont(font_name);
            anim[i].text_settings.font_size = font_size;
            
            anim[i].anim_settings.speed_x = speed;

            anim[i].initSettings(!heavy_change);
            heavy_change = false;
        }
    }

    for (size_t i = 0; i < 4; i++)
    {
        anim[i].update(deltaTime);
    }
}

void TextScene::draw(Graphics &g)
{
    g.clear();

    for (size_t i = 0; i < 4; i++)
    {
        anim[i].draw(g);
    }

    // for (size_t i = 0; i < txts.size(); i++)
    // {
    //     g.drawText(
    //         0,
    //         -(font_mgr.getFont(font_name).max_Yoffset) * (i + 1) * font_size, //+ (font_name == FONT_MONOSPACE ? (font_size + 1): 0)
    //         txts[i],
    //         font_mgr.getFont(font_name),
    //         font_size,
    //         brightness);
    // }
}

void TextScene::onCommand(uint8_t op_code, ByteReader *br)
{
    // Serial.println("ONCOMMAND WORKING...");

    switch (op_code)
    {
    case BLE_CMD_SCENE::OP_SET_TEXT:
        br->string(txt, br->size - 1);
        break;

    case BLE_CMD_SCENE::OP_CHANGE_FONT_SIZE:
        br->u8(font_size);
        heavy_change = true;
        break;

    case BLE_CMD_SCENE::OP_CHANGE_FONT:
        uint8_t b;
        br->u8(b);
        if (b == 0x01)
        {
            font_name = FONT_MONOSPACE;
        }
        if (b == 0x02)
        {
            font_name = FONT_NATALIA;
        }
        break;

    case BLE_CMD_SCENE::OP_CHG_BRIGHTNESS:
        uint8_t brg;
        br->u8(brg);

        brightness = brg;
        break;
    
    case BLE_CMD_SCENE::OP_SET_ANIM_STATUS:
        uint8_t v;
        br->u8(v);
        if(v == 0x02)
        {
            start_anim = true;
            speed = -10;
        }
        else {
            start_anim = false;
            speed = 0;
        }
        heavy_change = true;
        break;

    case BLE_CMD_SCENE::OP_SET_ANIM_SPEED:
        int8_t v2;
        br->i8(v2);
        speed = v2;

    default:
        break;
    }

    changed = true;
}
