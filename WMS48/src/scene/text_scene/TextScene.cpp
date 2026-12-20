#include "TextScene.h"
#include <cstring>

TextScene::TextScene(FontManager &font_mgr)
    : Scene(SceneIDs::TEXT_SCENE, font_mgr)
{
    txt = "";
    changed = true;
    font_size = 1;
    font_name = FONT_NATALIA;
}

TextScene::~TextScene()
{
}

void TextScene::setup()
{
}

void TextScene::onEnter()
{
}

void TextScene::onExit()
{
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
    }
}

void TextScene::draw(Graphics &g)
{
    g.clear();

    for (size_t i = 0; i < txts.size(); i++)
    {
        g.drawText(
            0,
            -font_mgr.getFont(font_name).max_Yoffset * (i + 1) * font_size + (font_name == FONT_MONOSPACE ? font_size : 0),
            txts[i],
            font_mgr.getFont(font_name),
            font_size,
            32);
    }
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

    case BLE_CMD_SCENE::OP_CHANGE_FONT_SIZE:
        br->u8(font_size);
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
    case BLE_CMD_SCENE::OP_UPDATE_STR_IN_TEXT:
        uint8_t mode, index;
        br->u8(mode);
        br->u8(index);
        if (mode == 0x01)
        {
            String x = "";
            br->string(x, br->size - 3);
            txt = "ADD at\n= ";
            txt += String(index) + "\n";
            txt += x;
        }
        else
        {
            txt = "RMV at\n= ";
            txt += String(index);
        }

        changed = true;
        break;

    default:
        break;
    }
    changed = true;
}
