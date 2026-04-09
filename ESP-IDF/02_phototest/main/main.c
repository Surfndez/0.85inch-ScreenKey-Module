/********************************************************************************
 * Author: Javen
 * Company: Waveshare
 * Modification Date: 2026/1/14
 * Description: USE ESP-IDF With st7735 which name is photoui for us to study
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



static const char *TAG = "photoui_click_DEMO";

// Button configuration
#define BUTTON_IO_NUM        GPIO_NUM_39
#define BUTTON_ACTIVE_LEVEL  0

// Image resources
LV_IMG_DECLARE(img1);  
LV_IMG_DECLARE(img2);  


static lv_obj_t *img_obj = NULL;
static bool is_show_img1 = true;  


/**
 * lv_photo_init
 */
static void lv_photo_init(void)
{
    lv_obj_t *scr = lv_scr_act(); 
    lv_obj_set_style_bg_color(scr, lv_color_hex(0x000000), 0);  
    lv_obj_set_style_bg_opa(scr, LV_OPA_100, 0);  
    
    img_obj = lv_img_create(scr);  
    lv_obj_align(img_obj, LV_ALIGN_BOTTOM_MID, 0, 0);
    lv_img_set_src(img_obj, &img1);  
    is_show_img1 = true;             
}


/**
 * button_click_cb
 */
static void button_click_cb(void *arg, void *data)
{
    ESP_LOGI(TAG, "Button clicked, switch image");
    
    if (lvgl_port_lock(100)) {
        if (is_show_img1) {
            lv_img_set_src(img_obj, &img2);  // change img2
            is_show_img1 = false;
        } else {
            lv_img_set_src(img_obj, &img1);  // change img1
            is_show_img1 = true;
        }
        lvgl_port_unlock();
    }
}


/**
 *  button_init
 */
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
    iot_button_register_cb(btn, BUTTON_PRESS_DOWN, NULL, button_click_cb, NULL);
}

void app_main(void)
{
    // lcd and lvgl, button init
    lcd_init();
    lvgl_init();                                                                                                                                                                                                                                                                                             
    // button_init();

    // if (lvgl_port_lock(0)) {
    //     lv_photo_init();
    //     lvgl_port_unlock();
    // }

}