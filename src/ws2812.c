#include "ws2812.h"

#include <zephyr/logging/log.h>
#include <zephyr/kernel.h>
#include <zephyr/drivers/led_strip.h>
#include <zephyr/device.h>
#include <zephyr/sys/util.h>
#include <string.h>


#define STRIP_NODE DT_ALIAS(led_strip)
#define STRIP_NUM_PIXELS DT_PROP(STRIP_NODE, chain_length)

#define RGB(_r, _g, _b) { .r = (_r), .g = (_g), .b = (_b) }

static const struct led_rgb colors[] = {
    RGB(0x0f, 0x00, 0x00), /* red */
    RGB(0x00, 0x0f, 0x00), /* green */
    RGB(0x00, 0x00, 0x0f), /* blue */
};

static struct led_rgb pixels[STRIP_NUM_PIXELS];
static const struct device *const strip = DEVICE_DT_GET(STRIP_NODE);

void ws2812_init(void)
{
    static size_t cursor = 0;
    static size_t color = 0;

    if (!device_is_ready(strip)) {
        return;
    }

 /* 三个LED分别显示红、绿、蓝 */
    memset(pixels, 0, sizeof(pixels));
    
         /* LED0: 红色 */
    pixels[0].r = 0x05;
    pixels[0].g = 0x00;
    pixels[0].b = 0x00;
    
    /* LED1: 绿色 */
    pixels[1].r = 0x00;
    pixels[1].g = 0x05;
    pixels[1].b = 0x00;
    
    /* LED2: 蓝色 */
    pixels[2].r = 0x00;
    pixels[2].g = 0x00;
    pixels[2].b = 0x05;
    
    /* 更新LED条带 */
    int rc = led_strip_update_rgb(strip, pixels, STRIP_NUM_PIXELS);
    if (rc) {
        printk("couldn't update strip: %d", rc);
    }
}
