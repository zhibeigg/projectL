cmake_minimum_required(VERSION 3.22)
# Enable CMake support for ASM and C languages
enable_language(C ASM)
# STM32CubeMX generated symbols (macros)
set(MX_Defines_Syms 
	USE_HAL_DRIVER 
	STM32F103xB
    $<$<CONFIG:Debug>:DEBUG>
)

# STM32CubeMX generated include paths
set(MX_Include_Dirs
    ${CMAKE_CURRENT_SOURCE_DIR}/../../Core/Inc
    ${CMAKE_CURRENT_SOURCE_DIR}/../../Drivers/STM32F1xx_HAL_Driver/Inc
    ${CMAKE_CURRENT_SOURCE_DIR}/../../Drivers/STM32F1xx_HAL_Driver/Inc/Legacy
    ${CMAKE_CURRENT_SOURCE_DIR}/../../Drivers/CMSIS/Device/ST/STM32F1xx/Include
    ${CMAKE_CURRENT_SOURCE_DIR}/../../Drivers/CMSIS/Include
)

# STM32CubeMX generated application sources
set(MX_Application_Src
    ${CMAKE_CURRENT_SOURCE_DIR}/../../Core/Src/main.c
    ${CMAKE_CURRENT_SOURCE_DIR}/../../Core/Src/gpio.c
    ${CMAKE_CURRENT_SOURCE_DIR}/../../Core/Src/i2c.c
    ${CMAKE_CURRENT_SOURCE_DIR}/../../Core/Src/stm32f1xx_it.c
    ${CMAKE_CURRENT_SOURCE_DIR}/../../Core/Src/stm32f1xx_hal_msp.c
    ${CMAKE_CURRENT_SOURCE_DIR}/../../Core/Src/sysmem.c
    ${CMAKE_CURRENT_SOURCE_DIR}/../../Core/Src/syscalls.c
    ${CMAKE_CURRENT_SOURCE_DIR}/../../startup_stm32f103xb.s
)

# STM32 HAL/LL Drivers
set(STM32_Drivers_Src
    ${CMAKE_CURRENT_SOURCE_DIR}/../../Core/Src/system_stm32f1xx.c
    ${CMAKE_CURRENT_SOURCE_DIR}/../../Drivers/STM32F1xx_HAL_Driver/Src/stm32f1xx_hal_gpio_ex.c
    ${CMAKE_CURRENT_SOURCE_DIR}/../../Drivers/STM32F1xx_HAL_Driver/Src/stm32f1xx_hal_i2c.c
    ${CMAKE_CURRENT_SOURCE_DIR}/../../Drivers/STM32F1xx_HAL_Driver/Src/stm32f1xx_hal.c
    ${CMAKE_CURRENT_SOURCE_DIR}/../../Drivers/STM32F1xx_HAL_Driver/Src/stm32f1xx_hal_rcc.c
    ${CMAKE_CURRENT_SOURCE_DIR}/../../Drivers/STM32F1xx_HAL_Driver/Src/stm32f1xx_hal_rcc_ex.c
    ${CMAKE_CURRENT_SOURCE_DIR}/../../Drivers/STM32F1xx_HAL_Driver/Src/stm32f1xx_hal_gpio.c
    ${CMAKE_CURRENT_SOURCE_DIR}/../../Drivers/STM32F1xx_HAL_Driver/Src/stm32f1xx_hal_dma.c
    ${CMAKE_CURRENT_SOURCE_DIR}/../../Drivers/STM32F1xx_HAL_Driver/Src/stm32f1xx_hal_cortex.c
    ${CMAKE_CURRENT_SOURCE_DIR}/../../Drivers/STM32F1xx_HAL_Driver/Src/stm32f1xx_hal_pwr.c
    ${CMAKE_CURRENT_SOURCE_DIR}/../../Drivers/STM32F1xx_HAL_Driver/Src/stm32f1xx_hal_flash.c
    ${CMAKE_CURRENT_SOURCE_DIR}/../../Drivers/STM32F1xx_HAL_Driver/Src/stm32f1xx_hal_flash_ex.c
    ${CMAKE_CURRENT_SOURCE_DIR}/../../Drivers/STM32F1xx_HAL_Driver/Src/stm32f1xx_hal_exti.c
    ${CMAKE_CURRENT_SOURCE_DIR}/../../Drivers/STM32F1xx_HAL_Driver/Src/stm32f1xx_hal_uart.c
    ${CMAKE_CURRENT_SOURCE_DIR}/../../Drivers/STM32F1xx_HAL_Driver/Src/stm32f1xx_hal_adc.c
    ${CMAKE_CURRENT_SOURCE_DIR}/../../Drivers/STM32F1xx_HAL_Driver/Src/stm32f1xx_hal_adc_ex.c
)

set(U8G2_SOURCES
    ${CMAKE_CURRENT_SOURCE_DIR}/../../Core/Src/u8g2/u8g2_bitmap.c
    ${CMAKE_CURRENT_SOURCE_DIR}/../../Core/Src/u8g2/u8g2_box.c
    ${CMAKE_CURRENT_SOURCE_DIR}/../../Core/Src/u8g2/u8g2_buffer.c
    ${CMAKE_CURRENT_SOURCE_DIR}/../../Core/Src/u8g2/u8g2_circle.c
    ${CMAKE_CURRENT_SOURCE_DIR}/../../Core/Src/u8g2/u8g2_cleardisplay.c
    ${CMAKE_CURRENT_SOURCE_DIR}/../../Core/Src/u8g2/u8g2_d_memory.c
    ${CMAKE_CURRENT_SOURCE_DIR}/../../Core/Src/u8g2/u8g2_d_setup.c
    ${CMAKE_CURRENT_SOURCE_DIR}/../../Core/Src/u8g2/u8g2_font.c
    ${CMAKE_CURRENT_SOURCE_DIR}/../../Core/Src/u8g2/u8g2_fonts.c
    ${CMAKE_CURRENT_SOURCE_DIR}/../../Core/Src/u8g2/u8g2_hvline.c
    ${CMAKE_CURRENT_SOURCE_DIR}/../../Core/Src/u8g2/u8g2_input_value.c
    ${CMAKE_CURRENT_SOURCE_DIR}/../../Core/Src/u8g2/u8g2_intersection.c
    ${CMAKE_CURRENT_SOURCE_DIR}/../../Core/Src/u8g2/u8g2_kerning.c
    ${CMAKE_CURRENT_SOURCE_DIR}/../../Core/Src/u8g2/u8g2_line.c
    ${CMAKE_CURRENT_SOURCE_DIR}/../../Core/Src/u8g2/u8g2_ll_hvline.c
    ${CMAKE_CURRENT_SOURCE_DIR}/../../Core/Src/u8g2/u8g2_message.c
    ${CMAKE_CURRENT_SOURCE_DIR}/../../Core/Src/u8g2/u8g2_polygon.c
    ${CMAKE_CURRENT_SOURCE_DIR}/../../Core/Src/u8g2/u8g2_selection_list.c
    ${CMAKE_CURRENT_SOURCE_DIR}/../../Core/Src/u8g2/u8g2_setup.c
    ${CMAKE_CURRENT_SOURCE_DIR}/../../Core/Src/u8g2/u8x8_string.c
    ${CMAKE_CURRENT_SOURCE_DIR}/../../Core/Src/u8g2/u8x8_u16toa.c
    ${CMAKE_CURRENT_SOURCE_DIR}/../../Core/Src/u8g2/u8x8_d_ssd1306_128x64_noname.c
        ../../Core/Src/u8g2/u8log.c
        ../../Core/Src/u8g2/u8log_u8g2.c
        ../../Core/Src/u8g2/u8log_u8x8.c
        ../../Core/Src/u8g2/u8x8_8x8.c
        ../../Core/Src/u8g2/u8x8_byte.c
        ../../Core/Src/u8g2/u8x8_cad.c
        ../../Core/Src/u8g2/u8x8_capture.c
        ../../Core/Src/u8g2/u8x8_d_a2printer.c
        ../../Core/Src/u8g2/u8x8_d_il3820_296x128.c
        ../../Core/Src/u8g2/u8x8_d_ist3020.c
        ../../Core/Src/u8g2/u8x8_d_ist7920.c
        ../../Core/Src/u8g2/u8x8_d_ks0108.c
        ../../Core/Src/u8g2/u8x8_d_lc7981.c
        ../../Core/Src/u8g2/u8x8_d_ld7032_60x32.c
        ../../Core/Src/u8g2/u8x8_d_ls013b7dh03.c
        ../../Core/Src/u8g2/u8x8_d_max7219.c
        ../../Core/Src/u8g2/u8x8_d_pcd8544_84x48.c
        ../../Core/Src/u8g2/u8x8_d_pcf8812.c
        ../../Core/Src/u8g2/u8x8_d_pcf8814_hx1230.c
        ../../Core/Src/u8g2/u8x8_d_sbn1661.c
        ../../Core/Src/u8g2/u8x8_d_sed1330.c
        ../../Core/Src/u8g2/u8x8_d_sh1106_64x32.c
        ../../Core/Src/u8g2/u8x8_d_sh1106_72x40.c
        ../../Core/Src/u8g2/u8x8_d_sh1107.c
        ../../Core/Src/u8g2/u8x8_d_sh1108.c
        ../../Core/Src/u8g2/u8x8_d_sh1122.c
        ../../Core/Src/u8g2/u8x8_d_ssd1305.c
        ../../Core/Src/u8g2/u8x8_d_ssd1306_48x64.c
        ../../Core/Src/u8g2/u8x8_d_ssd1306_64x32.c
        ../../Core/Src/u8g2/u8x8_d_ssd1306_64x48.c
        ../../Core/Src/u8g2/u8x8_d_ssd1306_96x16.c
        ../../Core/Src/u8g2/u8x8_d_ssd1306_128x32.c
        ../../Core/Src/u8g2/u8x8_d_ssd1309.c
        ../../Core/Src/u8g2/u8x8_d_ssd1316.c
        ../../Core/Src/u8g2/u8x8_d_ssd1317.c
        ../../Core/Src/u8g2/u8x8_d_ssd1318.c
        ../../Core/Src/u8g2/u8x8_d_ssd1322.c
        ../../Core/Src/u8g2/u8x8_d_ssd1325.c
        ../../Core/Src/u8g2/u8x8_d_ssd1326.c
        ../../Core/Src/u8g2/u8x8_d_ssd1327.c
        ../../Core/Src/u8g2/u8x8_d_ssd1329.c
        ../../Core/Src/u8g2/u8x8_d_ssd1606_172x72.c
        ../../Core/Src/u8g2/u8x8_d_ssd1607_200x200.c
        ../../Core/Src/u8g2/u8x8_d_st7511.c
        ../../Core/Src/u8g2/u8x8_d_st7528.c
        ../../Core/Src/u8g2/u8x8_d_st7565.c
        ../../Core/Src/u8g2/u8x8_d_st7567.c
        ../../Core/Src/u8g2/u8x8_d_st7586s_erc240160.c
        ../../Core/Src/u8g2/u8x8_d_st7586s_s028hn118a.c
        ../../Core/Src/u8g2/u8x8_d_st7588.c
        ../../Core/Src/u8g2/u8x8_d_st7920.c
        ../../Core/Src/u8g2/u8x8_d_st75256.c
        ../../Core/Src/u8g2/u8x8_d_st75320.c
        ../../Core/Src/u8g2/u8x8_d_stdio.c
        ../../Core/Src/u8g2/u8x8_d_t6963.c
        ../../Core/Src/u8g2/u8x8_d_uc1601.c
        ../../Core/Src/u8g2/u8x8_d_uc1604.c
        ../../Core/Src/u8g2/u8x8_d_uc1608.c
        ../../Core/Src/u8g2/u8x8_d_uc1610.c
        ../../Core/Src/u8g2/u8x8_d_uc1611.c
        ../../Core/Src/u8g2/u8x8_d_uc1617.c
        ../../Core/Src/u8g2/u8x8_d_uc1638.c
        ../../Core/Src/u8g2/u8x8_d_uc1701_dogs102.c
        ../../Core/Src/u8g2/u8x8_d_uc1701_mini12864.c
        ../../Core/Src/u8g2/u8x8_debounce.c
        ../../Core/Src/u8g2/u8x8_display.c
        ../../Core/Src/u8g2/u8x8_fonts.c
        ../../Core/Src/u8g2/u8x8_gpio.c
        ../../Core/Src/u8g2/u8x8_input_value.c
        ../../Core/Src/u8g2/u8x8_message.c
        ../../Core/Src/u8g2/u8x8_selection_list.c
        ../../Core/Src/u8g2/u8x8_setup.c
        ../../Core/Src/u8g2/u8x8_u8toa.c  # 0.96寸OLED驱动
)

# Drivers Midllewares



# Link directories setup
set(MX_LINK_DIRS)
# Project static libraries
set(MX_LINK_LIBS 
    STM32_Drivers
    ${TOOLCHAIN_LINK_LIBRARIES}
    
)
# Interface library for includes and symbols
add_library(stm32cubemx INTERFACE)
target_include_directories(stm32cubemx INTERFACE ${MX_Include_Dirs})
target_compile_definitions(stm32cubemx INTERFACE ${MX_Defines_Syms})

# Create STM32_Drivers static library
add_library(STM32_Drivers OBJECT)
target_sources(STM32_Drivers PRIVATE ${STM32_Drivers_Src})
target_link_libraries(STM32_Drivers PUBLIC stm32cubemx)

# 将U8g2源文件添加到项目中
add_library(U8g2 ${U8G2_SOURCES})
# 然后确保你的可执行文件链接U8g2库
target_link_libraries(${CMAKE_PROJECT_NAME} U8g2)

# Add STM32CubeMX generated application sources to the project
target_sources(${CMAKE_PROJECT_NAME} PRIVATE ${MX_Application_Src})

# Link directories setup
target_link_directories(${CMAKE_PROJECT_NAME} PRIVATE ${MX_LINK_DIRS})

# Add libraries to the project
target_link_libraries(${CMAKE_PROJECT_NAME} ${MX_LINK_LIBS})

# Add the map file to the list of files to be removed with 'clean' target
set_target_properties(${CMAKE_PROJECT_NAME} PROPERTIES ADDITIONAL_CLEAN_FILES ${CMAKE_PROJECT_NAME}.map)

# Validate that STM32CubeMX code is compatible with C standard
if((CMAKE_C_STANDARD EQUAL 90) OR (CMAKE_C_STANDARD EQUAL 99))
    message(ERROR "Generated code requires C11 or higher")
endif()
