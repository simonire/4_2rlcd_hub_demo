#include "st7305.h"

#include <string.h>

/* CH585M board wiring supplied for this project. */
#define LCD_TE_PIN              GPIO_Pin_1
#define LCD_CS_PIN              GPIO_Pin_12
#define LCD_DC_PIN              GPIO_Pin_10
#define LCD_RST_PIN             GPIO_Pin_2
#define LCD_MOSI_PIN            GPIO_Pin_14
#define LCD_SCK_PIN             GPIO_Pin_13

/* 400x300 ST7305 landscape format: one byte represents a 2x4 pixel block. */
#define LCD_DATA_WIDTH          (ST7305_WIDTH / 2U)
#define LCD_DATA_HEIGHT         (ST7305_HEIGHT / 4U)
#define LCD_BUFFER_SIZE         (LCD_DATA_WIDTH * LCD_DATA_HEIGHT)
#define LCD_SPI_CHUNK_SIZE      4095U

/* OSPTEK 4.2-inch ST7305 reference window. */
#define ST7305_COL_START        0x12U
#define ST7305_COL_END          0x2AU
#define ST7305_ROW_START        0x00U
#define ST7305_ROW_END          0xC7U
#define ST7305_B0_PARAM         0x64U
#define ST7305_MADCTL           0x48U

static uint8_t g_framebuffer[LCD_BUFFER_SIZE];

static void lcd_select(void)
{
    GPIOA_ResetBits(LCD_CS_PIN);
}

static void lcd_deselect(void)
{
    GPIOA_SetBits(LCD_CS_PIN);
}

static void lcd_write_byte(uint8_t value)
{
    SPI0_MasterSendByte(value);
}

static void lcd_write_command(uint8_t command)
{
    lcd_select();
    GPIOA_ResetBits(LCD_DC_PIN);
    lcd_write_byte(command);
    lcd_deselect();
}

static void lcd_write_parameter(uint8_t parameter)
{
    lcd_select();
    GPIOA_SetBits(LCD_DC_PIN);
    lcd_write_byte(parameter);
    lcd_deselect();
}

static void lcd_write_data(const uint8_t *data, uint16_t length)
{
    lcd_select();
    GPIOA_SetBits(LCD_DC_PIN);
    SPI0_MasterTrans((uint8_t *)data, length);
    /* FIFO empty can precede the final shift-register bit. Keep CS asserted. */
    while(!(R8_SPI0_INT_FLAG & RB_SPI_FREE)) {}
    lcd_deselect();
}

static void lcd_reset(void)
{
    GPIOA_SetBits(LCD_RST_PIN);
    mDelaymS(10);
    GPIOA_ResetBits(LCD_RST_PIN);
    mDelaymS(10);
    GPIOA_SetBits(LCD_RST_PIN);
    mDelaymS(10);
}

static void lcd_set_address_window(void)
{
    lcd_write_command(0x2A);
    lcd_write_parameter(ST7305_COL_START);
    lcd_write_parameter(ST7305_COL_END);
    lcd_write_command(0x2B);
    lcd_write_parameter(ST7305_ROW_START);
    lcd_write_parameter(ST7305_ROW_END);
    lcd_write_command(0x2C);
}

static void lcd_panel_init(void)
{
    static const uint8_t b3_data[] = {
        0xE5, 0xF6, 0x17, 0x77, 0x77, 0x77, 0x77, 0x77, 0x77, 0x71
    };
    static const uint8_t b4_data[] = {
        0x05, 0x46, 0x77, 0x77, 0x77, 0x77, 0x76, 0x45
    };
    static const uint8_t gate_data[] = {0x32, 0x03, 0x1F};

    lcd_write_command(0xD6);
    lcd_write_parameter(0x13);
    lcd_write_parameter(0x02);
    lcd_write_command(0xD1);
    lcd_write_parameter(0x01);

    lcd_write_command(0xC0);
    lcd_write_parameter(0x12);
    lcd_write_parameter(0x0A);
    lcd_write_command(0xC1);
    lcd_write_parameter(115);
    lcd_write_parameter(0x3E);
    lcd_write_parameter(0x3C);
    lcd_write_parameter(0x3C);
    lcd_write_command(0xC2);
    lcd_write_parameter(0x00);
    lcd_write_parameter(0x21);
    lcd_write_parameter(0x23);
    lcd_write_parameter(0x23);
    lcd_write_command(0xC4);
    lcd_write_parameter(50);
    lcd_write_parameter(0x5C);
    lcd_write_parameter(0x5A);
    lcd_write_parameter(0x5A);
    lcd_write_command(0xC5);
    lcd_write_parameter(50);
    lcd_write_parameter(0x35);
    lcd_write_parameter(0x37);
    lcd_write_parameter(0x37);

    lcd_write_command(0xD8);
    lcd_write_parameter(0x80);
    lcd_write_parameter(0xE9);
    lcd_write_command(0xB2);
    lcd_write_parameter(0x12);

    lcd_write_command(0xB3);
    lcd_write_data(b3_data, sizeof(b3_data));
    lcd_write_command(0xB4);
    lcd_write_data(b4_data, sizeof(b4_data));
    lcd_write_command(0x62);
    lcd_write_data(gate_data, sizeof(gate_data));

    lcd_write_command(0xB7);
    lcd_write_parameter(0x13);
    lcd_write_command(0xB0);
    lcd_write_parameter(ST7305_B0_PARAM);

    lcd_write_command(0x11);
    mDelaymS(120);

    lcd_write_command(0xC9);
    lcd_write_parameter(0x00);
    lcd_write_command(0x36);
    lcd_write_parameter(ST7305_MADCTL);
    lcd_write_command(0x3A);
    lcd_write_parameter(0x11);
    lcd_write_command(0xB9);
    lcd_write_parameter(0x20);
    lcd_write_command(0xB8);
    lcd_write_parameter(0x29);

    lcd_write_command(0x2A);
    lcd_write_parameter(ST7305_COL_START);
    lcd_write_parameter(ST7305_COL_END);
    lcd_write_command(0x2B);
    lcd_write_parameter(ST7305_ROW_START);
    lcd_write_parameter(ST7305_ROW_END);

    lcd_write_command(0x35);
    lcd_write_parameter(0x00);
    lcd_write_command(0xD0);
    lcd_write_parameter(0xFF);
    lcd_write_command(0x38);
    lcd_write_command(0x29);
    lcd_write_command(0x20);
    lcd_write_command(0xBB);
    lcd_write_parameter(0x4F);
}

static void lcd_high_power_mode(void)
{
    lcd_write_command(0x38);
    mDelaymS(300);

    lcd_write_command(0xC1);
    lcd_write_parameter(115);
    lcd_write_parameter(0x3E);
    lcd_write_parameter(0x3C);
    lcd_write_parameter(0x3C);
    lcd_write_command(0xC2);
    lcd_write_parameter(0x00);
    lcd_write_parameter(0x21);
    lcd_write_parameter(0x23);
    lcd_write_parameter(0x23);
    lcd_write_command(0xC4);
    lcd_write_parameter(50);
    lcd_write_parameter(0x5C);
    lcd_write_parameter(0x5A);
    lcd_write_parameter(0x5A);
    lcd_write_command(0xC5);
    lcd_write_parameter(50);
    lcd_write_parameter(0x35);
    lcd_write_parameter(0x37);
    lcd_write_parameter(0x37);
    lcd_write_command(0xC9);
    lcd_write_parameter(0x00);
    mDelaymS(20);
}

void ST7305_Init(void)
{
    GPIOA_SetBits(LCD_CS_PIN | LCD_DC_PIN | LCD_RST_PIN);
    GPIOA_ModeCfg(LCD_CS_PIN | LCD_DC_PIN | LCD_RST_PIN, GPIO_ModeOut_PP_5mA);
    GPIOA_ModeCfg(LCD_SCK_PIN | LCD_MOSI_PIN, GPIO_ModeOut_PP_20mA);
    GPIOA_ModeCfg(LCD_TE_PIN, GPIO_ModeIN_Floating);

    SPI0_MasterDefInit();
    SPI0_DataMode(Mode0_HighBitINFront);
    SPI0_CLKCfg(4); /* SYSCLK / 4: 8 MHz when SYSCLK is 32 MHz. */

    lcd_reset();
    lcd_panel_init();
    lcd_high_power_mode();
    lcd_write_command(0x29);
    lcd_write_command(0x20);

    ST7305_Clear();
    ST7305_Flush();
}

void ST7305_Fill(uint8_t pattern)
{
    memset(g_framebuffer, pattern, sizeof(g_framebuffer));
}

void ST7305_Clear(void)
{
    ST7305_Fill(0x00);
}

void ST7305_DrawPixel(uint16_t x, uint16_t y, uint8_t color)
{
    uint16_t byte_x;
    uint16_t inverted_y;
    uint16_t block_y;
    uint32_t index;
    uint8_t local_x;
    uint8_t local_y;
    uint8_t bit;

    if((x >= ST7305_WIDTH) || (y >= ST7305_HEIGHT))
    {
        return;
    }

    byte_x = x / 2U;
    inverted_y = (uint16_t)(ST7305_HEIGHT - 1U - y);
    block_y = inverted_y / 4U;
    index = (uint32_t)byte_x * LCD_DATA_HEIGHT + block_y;
    local_x = (uint8_t)(x % 2U);
    local_y = (uint8_t)(inverted_y % 4U);
    bit = (uint8_t)(7U - ((local_y << 1) | local_x));

    if(color != 0U)
    {
        g_framebuffer[index] |= (uint8_t)(1U << bit);
    }
    else
    {
        g_framebuffer[index] &= (uint8_t)~(1U << bit);
    }
}

void ST7305_FillRect(uint16_t x, uint16_t y, uint16_t width, uint16_t height, uint8_t color)
{
    uint16_t px;
    uint16_t py;

    if((width == 0U) || (height == 0U) || (x >= ST7305_WIDTH) || (y >= ST7305_HEIGHT))
    {
        return;
    }
    if((uint32_t)x + width > ST7305_WIDTH)
    {
        width = (uint16_t)(ST7305_WIDTH - x);
    }
    if((uint32_t)y + height > ST7305_HEIGHT)
    {
        height = (uint16_t)(ST7305_HEIGHT - y);
    }

    for(py = y; py < (uint16_t)(y + height); ++py)
    {
        for(px = x; px < (uint16_t)(x + width); ++px)
        {
            ST7305_DrawPixel(px, py, color);
        }
    }
}

void ST7305_InvertRect(uint16_t x, uint16_t y, uint16_t width, uint16_t height)
{
    uint16_t px;
    uint16_t py;

    if((width == 0U) || (height == 0U) || (x >= ST7305_WIDTH) || (y >= ST7305_HEIGHT))
    {
        return;
    }
    if((uint32_t)x + width > ST7305_WIDTH)
    {
        width = (uint16_t)(ST7305_WIDTH - x);
    }
    if((uint32_t)y + height > ST7305_HEIGHT)
    {
        height = (uint16_t)(ST7305_HEIGHT - y);
    }

    for(py = y; py < (uint16_t)(y + height); ++py)
    {
        for(px = x; px < (uint16_t)(x + width); ++px)
        {
            uint16_t inverted_y = (uint16_t)(ST7305_HEIGHT - 1U - py);
            uint32_t index = (uint32_t)(px / 2U) * LCD_DATA_HEIGHT + (inverted_y / 4U);
            uint8_t bit = (uint8_t)(7U - (((inverted_y % 4U) << 1) | (px % 2U)));
            g_framebuffer[index] ^= (uint8_t)(1U << bit);
        }
    }
}

void ST7305_Flush(void)
{
    uint16_t offset = 0;

    lcd_set_address_window();
    lcd_select();
    GPIOA_SetBits(LCD_DC_PIN);
    while(offset < LCD_BUFFER_SIZE)
    {
        uint16_t remaining = (uint16_t)(LCD_BUFFER_SIZE - offset);
        uint16_t chunk = (remaining > LCD_SPI_CHUNK_SIZE) ? LCD_SPI_CHUNK_SIZE : remaining;
        SPI0_MasterTrans(&g_framebuffer[offset], chunk);
        offset = (uint16_t)(offset + chunk);
    }
    lcd_deselect();
}

uint8_t ST7305_ReadTE(void)
{
    return GPIOA_ReadPortPin(LCD_TE_PIN) ? 1U : 0U;
}
