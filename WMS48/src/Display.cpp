#include "Display.h"
#include "soc/gpio_struct.h"

Display *Display::instance = nullptr;

#define COL_CLK_HIGH() (GPIO.out_w1ts = (1UL << 25))
#define COL_CLK_LOW() (GPIO.out_w1tc = (1UL << 25))

#define COL_LATCH_HIGH() (GPIO.out_w1ts = (1UL << 27))
#define COL_LATCH_LOW() (GPIO.out_w1tc = (1UL << 27))

#define COL_DATA_HIGH() (GPIO.out1_w1ts.val = (1UL << (33 - 32)))
#define COL_DATA_LOW() (GPIO.out1_w1tc.val = (1UL << (33 - 32)))

#define COL_OE_HIGH() (GPIO.out1_w1ts.val = (1UL << (32 - 32)))
#define COL_OE_LOW() (GPIO.out1_w1tc.val = (1UL << (32 - 32)))

#define ROW_CLK_HIGH() (GPIO.out_w1ts = (1UL << 2))
#define ROW_CLK_LOW() (GPIO.out_w1tc = (1UL << 2))

#define ROW_LATCH_HIGH() (GPIO.out_w1ts = (1UL << 5))
#define ROW_LATCH_LOW() (GPIO.out_w1tc = (1UL << 5))

#define ROW_DATA_HIGH() (GPIO.out_w1ts = (1UL << 18))
#define ROW_DATA_LOW() (GPIO.out_w1tc = (1UL << 18))

#define ROW_OE_HIGH() (GPIO.out_w1ts = (1UL << 17))
#define ROW_OE_LOW() (GPIO.out_w1tc = (1UL << 17))

Display::Display()
{
    current_row = 0;
}

Display::~Display()
{
    
}

void Display::setup(uint8_t refresh_freq_hz)
{
    pinMode(config::display::columns_clk, OUTPUT);
    pinMode(config::display::columns_data, OUTPUT);
    pinMode(config::display::columns_latch, OUTPUT);
    pinMode(config::display::columns_oe, OUTPUT);

    pinMode(config::display::rows_clk, OUTPUT);
    pinMode(config::display::rows_data, OUTPUT);
    pinMode(config::display::rows_latch, OUTPUT);
    pinMode(config::display::rows_oe, OUTPUT);

    calculateRefresh(refresh_freq_hz);
    setBrightness(1);

    instance = this;

    timer = timerBegin(10000000); // 1MHz clock

    timerAttachInterrupt(timer, &Display::refreshISR);
    timerAlarm(timer, ticks_per_row_refresh, true, 0);

    ROW_OE_HIGH();

    buildBitPlanes();
}

void Display::update()
{
    buildBitPlanes();
}

void Display::setPixelRaw(int x, int y, uint8_t value)
{
    if(x < 0 || y < 0 || x > 47 || y > 31)
        return;
        
    if (value > MAX_BRIGHTNESS)
        value = MAX_BRIGHTNESS;
    abstract_buffer[x][y] = value;
}


void Display::clear()
{
    for (size_t x = 0; x < WIDTH; x++)
    {
        for (size_t y = 0; y < HEIGHT; y++)
        {
            abstract_buffer[x][y] = 0;
        }
    }
}

void Display::setNewRefreshRate(uint8_t refresh_freq_hz)
{
    float b = getBrightness();
    calculateRefresh(refresh_freq_hz);
    setBrightness(b);
    
}

/*
 level of brightness modifys time of refreshing one row. if it is too low, then esp32 get stuck, stops responding

*/
void Display::setBrightness(float _brightness)
{
    if (_brightness < 0)
        _brightness = 0.1f;
    if (_brightness > 1.0f)
        _brightness = 1.0f;

    modified_ticks_per_row = ticks_per_row_refresh * _brightness;

    if (modified_ticks_per_row < 30)
    {
        modified_ticks_per_row = 30;
    }

    Serial.printf("modified_ticks_per_row = %i", modified_ticks_per_row);
}

float Display::getBrightness()
{
    return (float)modified_ticks_per_row / (float)ticks_per_row_refresh;
}

void Display::calculateRefresh(uint8_t refresh_freq_hz)
{
    if (refresh_freq_hz == 0)
        refresh_freq_hz = 1;

    double frame_period_ms = 1000.0 / refresh_freq_hz;
    double smallest_bitplane_row_refresh_us =
        frame_period_ms * 1000.0 / 31.0 / 32.0;

    ticks_per_row_refresh = smallest_bitplane_row_refresh_us / 0.1;
}

void Display::buildBitPlanes()
{
    if (build_bitplane_ready)
        return;

    int m, which_buff;

    for (byte i = 0; i < 5; i++) // each bitplanes loop
    {
        for (byte j = 0; j < HEIGHT; j++) // each row loop
        {
            for (byte g = 0; g < 6; g++) // clean all bytes
            {
                ptr_rebuild_bitplane[i][j][g] = 0;
            }

            for (byte l = 0; l < WIDTH; l++) // each column loop
            {
                if (abstract_buffer[l][j] & (1 << (i))) // 101 & 010 => 0 or 101 & 100 => 1
                {
                    m = map_x[l];
                    which_buff = (m - (m % 8)) / 8;

                    ptr_rebuild_bitplane[i][j][which_buff] =
                        ptr_rebuild_bitplane[i][j][which_buff] | (1 << (m % 8));
                }
            }
        }
    }
    build_bitplane_ready = true;
}

void Display::swapBitplaneBuffer()
{
    if (ptr_ready_bitplane == bitplanes_A)
    {
        ptr_ready_bitplane = bitplanes_B;
        ptr_rebuild_bitplane = bitplanes_A;
    }
    else
    {
        ptr_ready_bitplane = bitplanes_A;
        ptr_rebuild_bitplane = bitplanes_B;
    }
}

void Display::iram_refresh_finished()
{
    if (build_bitplane_ready)
    {
        build_bitplane_ready = false;
        swapBitplaneBuffer();
    }
}

void Display::refresh_row(int row)
{
    ROW_LATCH_LOW();
    ROW_CLK_LOW();

    for (byte i = 0; i < 4; i++)
    {
        buff_rows[i] = 0;
    }

    int pr = map_y[row]; // physical row
    int which_buff = (pr - (pr % 8)) / 8;
    buff_rows[which_buff] = buff_rows[which_buff] | (1 << (pr % 8));

    for (size_t i = 0; i < 4; i++)
    {

        for (uint8_t j = 0; j < 8; j++) // shifts out bits to shift registers
        {
            if (buff_rows[i] & (1 << j))
            {
                ROW_DATA_LOW();
            }
            else
            {
                ROW_DATA_HIGH();
            }

            // Tiny inline toggle for the clock
            ROW_CLK_HIGH();
            ROW_CLK_LOW();
        }
    }

    ROW_LATCH_HIGH();
    ROW_LATCH_LOW();

    ROW_OE_LOW();
    COL_OE_LOW();
}

void Display::refresh_cols(int current_row, int current_bitplane)
{
    COL_OE_HIGH();
    ROW_OE_HIGH();

    COL_LATCH_LOW();
    COL_CLK_LOW();

    uint8_t t;

    for (byte i = 0; i < 6; i++)
    {
        t = ptr_ready_bitplane[current_bitplane][current_row][i];

        /* 0 - turned off, 1 - turned on*/

        for (uint8_t i = 0; i < 8; i++)
        {
            if (t & (1 << i))
            {
                COL_DATA_HIGH();
            }
            else
            {
                COL_DATA_LOW();
            }

            COL_CLK_HIGH();
            COL_CLK_LOW();
        }
    }

    COL_LATCH_HIGH();
    COL_LATCH_LOW();
}

void IRAM_ATTR Display::refreshISR()
{
    instance->refresh_cols(instance->current_row, instance->current_bitplane);

    instance->refresh_row(instance->current_row);

    instance->current_row = instance->current_row + 1;

    if (instance->current_row >= HEIGHT)
    {
        instance->current_row = 0;
        instance->current_bitplane = instance->current_bitplane + 1;
        if (instance->current_bitplane > 4)
        {
            instance->current_bitplane = 0;
            instance->iram_refresh_finished();
        }
    }

    int next_alarm_ticks = instance->modified_ticks_per_row * (1 << instance->current_bitplane);

    timerAlarm(instance->timer, next_alarm_ticks, true, 0);
}