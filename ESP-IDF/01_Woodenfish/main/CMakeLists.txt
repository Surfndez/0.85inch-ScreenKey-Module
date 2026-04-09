# 初始化源文件和包含目录
set(SOURCES
    "./main.c"
    "./lcd_driver/lcd_driver.c"
    "./lvgl_driver/lvgl_driver.c"
    "./img1.c"
    "./img2.c"
)

set(INCLUDE_DIRS
    "."
    "./lcd_driver"
    "./lvgl_driver"

)

# 注册组件
idf_component_register(
    SRCS ${SOURCES}
    INCLUDE_DIRS ${INCLUDE_DIRS}
)