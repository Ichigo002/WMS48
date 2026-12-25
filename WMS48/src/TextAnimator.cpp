#include "TextAnimator.h"

TextAnimator::TextAnimator()
{
    t = &text_settings;
    a = &anim_settings;
}

TextAnimator::~TextAnimator()
{
}

void TextAnimator::update(float deltaTime)
{
    if (is_paused || !is_playing)
        return;

    if (a->animation_mode == AnimMode::SINGLE)
    {
        if ((a->speed_x > 0 && pos_x > WIDTH + 1) ||
            (a->speed_x < 0 && pos_x + txt_w + 1 < 0) ||
            (a->speed_y > 0 && pos_y > HEIGHT + 1) ||
            (a->speed_y < 0 && pos_y + txt_h + 1 < 0))
        {
            stop();
            return;
        }
    }
    if (a->animation_mode == AnimMode::LOOP)
    {
        if (a->speed_x > 0 && pos_x > WIDTH) // right edge
        {
            pos_x = -txt_w;
        }
        if (a->speed_x < 0 && pos_x + txt_w + 1 < 0) // left edge
        {
            pos_x = WIDTH;
        }
        if (a->speed_y > 0 && pos_y > HEIGHT) // bottom edge
        {
            pos_y = -txt_h;
        }
        if (a->speed_y < 0 && pos_y + txt_h < 0) // top edge
        {
            pos_y = HEIGHT;
        }
    }
    if (a->animation_mode == AnimMode::PING_PONG_OUTSIDE)
    {
        if (a->speed_x > 0 && pos_x > WIDTH) // right edge
        {
            a->speed_x *= -1;
        }
        if (a->speed_x < 0 && pos_x + txt_w + 1 < 0) // left edge
        {
            a->speed_x *= -1;
        }
        if (a->speed_y > 0 && pos_y > HEIGHT) // bottom edge
        {
            a->speed_y *= -1;
        }
        if (a->speed_y < 0 && pos_y + txt_h < 0) // top edge
        {
            a->speed_y *= -1;
        }
    }
    if (a->animation_mode == AnimMode::PING_PONG_INSIDE)
    {
        if (a->speed_x > 0 && pos_x + txt_w-1 > WIDTH+1) // right edge
        {
            a->speed_x *= -1;
        }
        if (a->speed_x < 0 && pos_x < 0) // left edge
        {
            a->speed_x *= -1;
        }
        if (a->speed_y > 0 && pos_y + txt_h-1 > HEIGHT) // bottom edge
        {
            a->speed_y *= -1;
        }
        if (a->speed_y < 0 && pos_y < 0) // top edge // fix bug
        {
            a->speed_y *= -1;
        }
    }

    prev_x = pos_x;
    prev_y = pos_y;

    pos_x += a->speed_x * deltaTime;
    pos_y += a->speed_y * deltaTime;
}

void TextAnimator::hardUpdatePosX(float posx2)
{
    if (is_paused || !is_playing)
        return;
    pos_x = posx2;

    prev_x = pos_x;
    prev_y = pos_y;
}

void TextAnimator::draw(Graphics &g)
{
    if (!is_cleaned && !is_playing)
    {
        is_cleaned = true;
        g.drawFilledRect(prev_x, prev_y, txt_w, txt_h, 0);
        g.drawFilledRect(pos_x, pos_y, txt_w, txt_h, 0);
    }

    if (is_paused || !is_playing)
        return;

    // Serial.printf("drawFilledRect top=%d y=%d sum=%d h=%d color=%d\n",
    //    (int)txt_top, (int)prev_y, (int)pos_y + txt_top, (int)txt_h, 0);
    g.drawFilledRect(prev_x, prev_y, txt_w, txt_h, 0);
    g.drawText(pos_x, pos_y + txt_top, t->text, *t->font, t->font_size, t->brightness);
}

int TextAnimator::initSettings(bool force_running)
{
    if (t->font == nullptr)
    {
        Serial.println("Font* font is nullptr in TextAnimator.text_params, can't start aniamtion");
        return -1;
    }

    if(!force_running)
    {
        pos_x = a->start_pos_x;
        pos_y = a->start_pos_y;
    }


    txt_w = t->font->getTextWidth(t->text, t->font_size);
    txt_h = t->font->getTextHeight(t->text, t->font_size);

    txt_top = t->font->getTextTopOffset(t->text, t->font_size);

    return 0;
}

float TextAnimator::getPosX()
{
    return pos_x;
}

void TextAnimator::start()
{
    if (!is_playing && !is_paused)
    {
        if (initSettings() != 0)
            return;
    }
    is_cleaned = false;
    is_playing = true;
}

void TextAnimator::restart()
{
    is_playing = is_paused = false;
    start();
}

void TextAnimator::pause()
{
    is_paused = true;
}

void TextAnimator::unpause()
{
    is_paused = false;
}

bool TextAnimator::isAnimationPlaying()
{
    return is_playing;
}

bool TextAnimator::isAnimationStopped()
{
    return (!is_playing && !is_paused);
}

bool TextAnimator::isAnimationPaused()
{
    return is_paused;
}

void TextAnimator::stop()
{
    is_playing = false;
    is_paused = false;
    is_cleaned = false;
}