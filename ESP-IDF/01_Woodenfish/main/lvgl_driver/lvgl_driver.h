#ifndef LVGL_DRIVER_H  
#define LVGL_DRIVER_H

#include "esp_lvgl_port.h"
#include "lcd_driver.h"
#include "driver/spi_master.h"
#include "esp_lcd_panel_io.h"
#include "esp_lcd_panel_ops.h"

extern lv_display_t *lvgl_disp;

esp_err_t lvgl_init(void);

#endif  