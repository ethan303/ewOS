#include <stdio.h>
#include "esp_log.h"
#include "driver/i2c_master.h"
#include "driver/gpio.h"
#include "freertos/FreeRTOS.h"
#include "pins.h"
#include "axp2101.h"

const char* dev_init = "DEVICE INIT";

// Initialization
i2c_master_dev_handle_t axp2101_dev_handle;
void i2c_init();

void app_main(void)
{
    vTaskDelay(pdMS_TO_TICKS(2000));
    ESP_LOGI(dev_init, "Initializing system...");
    i2c_init(); // Initialize I2C bus for ICs that will utilize it
    axp_init();
    while(1) { vTaskDelay(pdMS_TO_TICKS(1000)); ESP_LOGI("MAIN TASK", "Alive!"); }
}

void i2c_init(){
    i2c_master_bus_config_t i2c_mst_config = {
        .clk_source = I2C_CLK_SRC_DEFAULT,
        .i2c_port = 0,
        .scl_io_num = ESP_SCL,
        .sda_io_num = ESP_SDA,
        .glitch_ignore_cnt = 7,
        .flags.enable_internal_pullup = true,
    };
    i2c_master_bus_handle_t bus_handle;
    ESP_ERROR_CHECK(i2c_new_master_bus(&i2c_mst_config, &bus_handle));
    // Bus installed, now add devices:

    // AXP2101 PMIC
    i2c_device_config_t axp2101_dev_cfg = {
        .dev_addr_length = I2C_ADDR_BIT_7,
        .device_address = (0x68 >> 1),
        .scl_speed_hz = 100000
    };
    
    ESP_ERROR_CHECK(i2c_master_bus_add_device(bus_handle, &axp2101_dev_cfg, &axp2101_dev_handle));

}
