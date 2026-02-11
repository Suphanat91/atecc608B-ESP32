#include <stdio.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

#include "driver/i2c.h"
#include "cryptoauthlib.h"

// ====== ปรับค่าตรงนี้ตามการต่อสาย ======
#define I2C_MASTER_PORT I2C_NUM_0
#define I2C_MASTER_SDA_IO 8
#define I2C_MASTER_SCL_IO 9
#define I2C_MASTER_FREQ_HZ 400000
// =======================================

static void i2c_master_init(void)
{
    i2c_config_t conf = {
        .mode = I2C_MODE_MASTER,
        .sda_io_num = I2C_MASTER_SDA_IO,
        .scl_io_num = I2C_MASTER_SCL_IO,
        .sda_pullup_en = GPIO_PULLUP_ENABLE,
        .scl_pullup_en = GPIO_PULLUP_ENABLE,
        .master.clk_speed = I2C_MASTER_FREQ_HZ};

    i2c_param_config(I2C_MASTER_PORT, &conf);
    i2c_driver_install(I2C_MASTER_PORT, conf.mode, 0, 0, 0);
}

void app_main(void)
{
    printf("\n--- ESP32-S3 + ATECC608B Read Serial Number ---\n");

    // 1) init I2C ของ ESP32 ก่อน
    i2c_master_init();

    // 2) config ให้ CryptoAuthLib
ATCAIfaceCfg cfg = {
    .iface_type             = ATCA_I2C_IFACE,
    .devtype                = ATECC608B,
    .atcai2c.address        = 0xC0,   // เปลี่ยนตรงนี้ (8-bit I2C address)
    .atcai2c.bus            = I2C_MASTER_PORT,
    .atcai2c.baud           = I2C_MASTER_FREQ_HZ,
    .wake_delay             = 1500,
    .rx_retries             = 20
};


    // 3) init cryptoauthlib
    ATCA_STATUS status = atcab_init(&cfg);
    if (status != ATCA_SUCCESS)
    {
        printf("atcab_init() failed: %d\n", status);
        return;
    }

    // 4) read serial
    uint8_t sn[9] = {0};
    status = atcab_read_serial_number(sn);
    if (status != ATCA_SUCCESS)
    {
        printf("atcab_read_serial_number() failed: %d\n", status);
        atcab_release();
        return;
    }

    printf("Serial Number: ");
    for (int i = 0; i < 9; i++)
    {
        printf("%02X", sn[i]);
    }
    printf("\n");

    // 5) release
    atcab_release();
}
