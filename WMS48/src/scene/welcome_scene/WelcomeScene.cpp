#include "WelcomeScene.h"
#include "BLE/Protocol.h"

WelcomeScene::WelcomeScene(FontManager &font_mgr)
    : Scene(SceneIDs::WELCOME_SCENE, font_mgr)
{

    for (size_t i = 0; i < asize; i++)
    {
        a[i].text_settings.font = &font_mgr.getFont(FONT_NATALIA);
        a[i].anim_settings.animation_mode = AnimMode::SINGLE;
    }

    a[0].text_settings.text = "WMS48";

    a[1].text_settings.text = "world.";

    a[2].text_settings.text = "execute";

    a[3].text_settings.text = "(me);";
}

WelcomeScene::~WelcomeScene()
{
}

void WelcomeScene::setup()
{
    int y_off = 15;
    int st_pos = 2 * HEIGHT;

    for (size_t i = 0; i < asize; i++)
    {
        a[i].anim_settings.speed_x = 0;
        a[i].anim_settings.speed_y = anim_speed;
        a[i].anim_settings.start_pos_y = st_pos + 9 * i + y_off * (i == 0 ? 0 : 1);
    }

    a[0].anim_settings.start_pos_x = 8;

    a[1].anim_settings.start_pos_x = 0;

    a[2].anim_settings.start_pos_x = 9;

    a[3].anim_settings.start_pos_x = 24;
}

void WelcomeScene::onEnter()
{
    for (size_t i = 0; i < asize; i++)
    {
        a[i].start();
    }
}

void WelcomeScene::onExit()
{
    for (size_t i = 0; i < asize; i++)
    {
        a[i].stop();
    }
}

void WelcomeScene::update(float deltaTime)
{
    for (size_t i = 0; i < asize; i++)
    {
        a[i].update(deltaTime);
    }

    if (!a[asize-1].isAnimationPlaying())
    {
        SceneManager::instance->switchScene(SceneIDs::PONG_SAVER_SCENE);
    }
}

void WelcomeScene::draw(Graphics &g)
{
    for (size_t i = 0; i < asize; i++)
    {
        a[i].draw(g);
    }
}

void WelcomeScene::onCommand(const uint8_t *data, size_t n)
{
    // ByteReader r(data, n);
    // uint8_t op;
    // if(!r.u8(op)) return;

    // switch (op)
    // {
    // case BLE_CMD_SCENE::OP_UPDATE_VALUES:
    //     int8_t v;
    //     if(r.i8(v))
    //     {
    //         speed_y = v;
    //         setup();
    //         onEnter();
    //     }
    //     r.skip(n-2);
    //     break;

    // default:
    //     break;
    // }
}
