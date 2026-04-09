/********************************************************************************
 * Author: Javen
 * Company: Waveshare
 * Modification Date: 2026/1/14
 * Description: USE ESP-IDF With st7735 which name is woodenfish for us to study
 *  * @note    LCD Pin Definitions:
 *          - LCD_GPIO_SCLK (GPIO_NUM_6): SPI clock pin
 *          - LCD_GPIO_MOSI (GPIO_NUM_7): SPI data output pin (ST7735 single-wire mode)
 *          - LCD_GPIO_RST  (GPIO_NUM_38): Reset pin
 *          - LCD_GPIO_DC   (GPIO_NUM_4):  Command/data distinction pin
 *          - LCD_GPIO_CS   (GPIO_NUM_5):  Chip select pin
 *          - LCD_GPIO_BL   (GPIO_NUM_40): Backlight pin
 *          - KEY           (GPIO_NUM_39): Key input pin
 ********************************************************************************/
#include "string.h"
#include "esp_err.h"
#include "esp_log.h"
#include "esp_check.h"
#include "driver/gpio.h"
#include "driver/i2c_master.h"
#include "driver/spi_master.h"
#include "esp_lcd_panel_io.h"  
#include "esp_lcd_panel_ops.h" 
#include "esp_lvgl_port.h"
#include "demos/lv_demos.h"
#include "lcd_driver.h"
#include "lvgl_driver.h"

#include "driver/gpio.h"
#include "iot_button.h"
#include "button_gpio.h"



static const char *TAG = "Woodenfish_DEMO";

// Button configuration
#define BUTTON_IO_NUM        GPIO_NUM_39
#define BUTTON_ACTIVE_LEVEL  0

// Image resources
LV_IMG_DECLARE(img1);  
LV_IMG_DECLARE(img2);  

static lv_obj_t *img_obj = NULL;

// Image display duration (unit: ms)
#define SHOW_DURATION_MS     100


// Global variables: Only retain single-click and long-press related
static int merit_value = 0;
static lv_obj_t *label_value = NULL;
static lv_obj_t *label_plus_one = NULL;  
static lv_timer_t *hide_timer = NULL;    

static void lv_photo_init(void)
{
    img_obj = lv_img_create(lv_scr_act());
    lv_obj_align(img_obj, LV_ALIGN_BOTTOM_MID, 0, 0);
    lv_img_set_src(img_obj, &img1);  // Show image1 by default
}

/**
 * UI initialization
 */
void lv_tale_ui()
{
    // Black background
    lv_obj_set_style_bg_color(lv_scr_act(), lv_color_hex(0x000000), 0);
    lv_obj_set_style_bg_opa(lv_scr_act(), LV_OPA_100, 0);

    // 1. "Merit : " text label (white)
    lv_obj_t *label_merit = lv_label_create(lv_scr_act());
    lv_label_set_text(label_merit, "Merit : ");
    lv_obj_set_style_text_color(label_merit, lv_color_hex(0xFFFFFF), 0);
    lv_obj_set_style_pad_all(label_merit, 2, 0);
    lv_obj_align(label_merit, LV_ALIGN_TOP_LEFT, 10, 5);

    // 2. Value label (white, global variable)
    label_value = lv_label_create(lv_scr_act());
    lv_label_set_text(label_value, "0");
    lv_obj_set_style_text_color(label_value, lv_color_hex(0xE8B339), 0);
    lv_obj_set_style_pad_all(label_value, 2, 0);
    lv_obj_align_to(label_value, label_merit, LV_ALIGN_RIGHT_MID, 15, 0);

    // 3. "+1" label (white, hidden by default)
    label_plus_one = lv_label_create(lv_scr_act());
    lv_label_set_text(label_plus_one, "+1");
    lv_obj_set_style_text_color(label_plus_one, lv_color_hex(0xE8B339), 0);
    lv_obj_set_style_pad_all(label_plus_one, 2, 0);
    lv_obj_align_to(label_plus_one, label_value, LV_ALIGN_RIGHT_MID, 50, 10);
    lv_obj_add_flag(label_plus_one, LV_OBJ_FLAG_HIDDEN);
}


/**
 * Update value label (thread-safe)
 */
static void update_merit_label()
{
    if (lvgl_port_lock(100)) {
        char buf[4];
        sprintf(buf, "%d", merit_value);
        lv_label_set_text(label_value, buf);
        lvgl_port_unlock();
    }
}

/**
 * Image recovery timer callback: Restore default image + hide +1 label
 */
static void timer_recover_cb(lv_timer_t *timer)
{
    if (lvgl_port_lock(100)) {
        lv_img_set_src(img_obj, &img1);        // Restore default image
        lv_obj_add_flag(label_plus_one, LV_OBJ_FLAG_HIDDEN);  // Hide +1 label
        lvgl_port_unlock();
    }
}


/**
 * Instant press callback: Only handle single click (respond immediately on press)
 */
static void button_click_down_cb(void *arg, void *data)
{
    // Execute single-click logic immediately on press
    ESP_LOGI(TAG, "Instant press (single click): Show image2 + value +1");
    if (lvgl_port_lock(100)) {
        lv_img_set_src(img_obj, &img2);
        lvgl_port_unlock();
    }
    lv_obj_clear_flag(label_plus_one, LV_OBJ_FLAG_HIDDEN);  // Show +1 label
    merit_value = (merit_value + 1) % 100;  // Value +1 (cycle from 99→0)
    update_merit_label();

    // Start recovery timer: Restore default after SHOW_DURATION_MS
    if (hide_timer) lv_timer_del(hide_timer);
    hide_timer = lv_timer_create(timer_recover_cb, SHOW_DURATION_MS, NULL);
}

/**
 * Long press release callback: Reset value to 0
 */
static void button_long_press_up_cb(void *arg, void *data)
{
    ESP_LOGI(TAG, "Long press released: Value reset to 0");
    merit_value = 0;
    update_merit_label();

    // Reset recovery timer (if exists)
    if (hide_timer) {
        lv_timer_del(hide_timer);
        hide_timer = NULL;
    }
}


void button_init(void)
{
    const button_config_t btn_cfg = {
        .short_press_time = 20,  
    };
    const button_gpio_config_t btn_gpio_cfg = {
        .gpio_num = BUTTON_IO_NUM,
        .active_level = BUTTON_ACTIVE_LEVEL,
        .disable_pull = false,
    };
    static button_handle_t btn = NULL;
    ESP_ERROR_CHECK(iot_button_new_gpio_device(&btn_cfg, &btn_gpio_cfg, &btn));
    iot_button_register_cb(btn, BUTTON_PRESS_DOWN, NULL, button_click_down_cb, NULL);
    iot_button_register_cb(btn, BUTTON_LONG_PRESS_UP, NULL, button_long_press_up_cb, NULL);
}



void app_main(void)
{
    // lcd and lvgl, button init
    lcd_init();
    lvgl_init();
    button_init();

    // vTaskDelay(pdMS_TO_TICKS(5000));

    // lcd_fill_screen(lcd_panel, 0xF800); // full of red
    // vTaskDelay(pdMS_TO_TICKS(2000));

    // lcd_fill_screen(lcd_panel, 0x07E0); // full of green
    // vTaskDelay(pdMS_TO_TICKS(2000));

    // lcd_fill_screen(lcd_panel, 0x001F); // full of blue
    // vTaskDelay(pdMS_TO_TICKS(2000));

    // lcd_fill_screen(lcd_panel, 0xFFE0); // full of yellow
    // vTaskDelay(pdMS_TO_TICKS(2000));


    if (lvgl_port_lock(0)) {

        lv_photo_init();
        lv_tale_ui();

        lvgl_port_unlock();
    }

}