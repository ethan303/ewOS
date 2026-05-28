#include "axp2101.h"
extern i2c_master_dev_handle_t axp2101_dev_handle;
const char* axp_init = "AXP2101 INIT";
esp_err_t axp_init(){
    // Check device alive
    i2c_master_bus_handle_t handle;
    ESP_ERROR_CHECK(i2c_master_get_bus_handle(0, &handle));
    if(i2c_master_probe(handle, (0x68 >> 1), -1) != ESP_OK){
        ESP_LOGE(axp_init, "AXP device not found on I2C bus");
        return ESP_FAIL;
    } else {
        ESP_LOGI(axp_init, "AXP device alive on i2c bus");
    }
    
    return ESP_OK;
}