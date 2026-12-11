#include <util/delay.h>
#include <math.h>
#include <stdint.h>

#include "hovercraft_settings.h"
#include "imu.h"
#include "clock.h"

float yaw_angle = 0.0f;

static float gyro_z_axis_offset = 0.0f;
static uint32_t imu_previous_time = 0;

/*
Two-Wire Interface (TWI) REGISTERS

TWCR : Control Register
TWEN : Enable peripheral
TWSTA : send START condition
TWSTO : send STOP condition
TWINT : Interrupt flag = done = 1 -> clear by writing 1
TWDR : Data Register
TWEA : Acknowledge bit
TWBR & TWSR : set clock speed

*/

void initialize_i2c_at_100kHz(void)
{
    TWSR = 0;
    TWBR = 72; // F_CPU / (16+2*TWBR*prescaler) = 100kHz
    TWCR = (1 << TWEN);
    PORTC |= (1 << PC4) | (1 << PC5);
}

static void i2c_start_signal(void)
{
    TWCR = (1 << TWINT) | (1 << TWSTA) | (1 << TWEN);
    while (!(TWCR & (1 << TWINT)))
        ;
}

static void i2c_release_bus(void)
{
    TWCR = (1 << TWINT) | (1 << TWEN) | (1 << TWSTO);
    while (TWCR & (1 << TWSTO))
        ;
}

static void i2c_transmit_byte(uint8_t data)
{
    TWDR = data;
    TWCR = (1 << TWINT) | (1 << TWEN);
    while (!(TWCR & (1 << TWINT)))
        ;
}

static uint8_t i2c_read_byte(void)
{
    TWCR = (1 << TWINT) | (1 << TWEN) | (1 << TWEA);
    while (!(TWCR & (1 << TWINT)))
        ;
    return TWDR;
}

static uint8_t i2c_read_last_byte(void)
{
    TWCR = (1 << TWINT) | (1 << TWEN);
    while (!(TWCR & (1 << TWINT)))
        ;
    return TWDR;
}

void reset_yaw_angle(void)
{
    yaw_angle = 0.0f;
    imu_previous_time = get_ms_since_startup();
}

static void set_mpu_register_value(uint8_t reg, uint8_t value)
{
    i2c_start_signal();
    i2c_transmit_byte((MPU_I2C_ADDRESS << 1) | 0);
    i2c_transmit_byte(reg);
    i2c_transmit_byte(value);
    i2c_release_bus();
}

static void read_bytes_from_mpu_registers(uint8_t reg, uint8_t *buffer, uint8_t byte_amount)
{
    i2c_start_signal();
    i2c_transmit_byte((MPU_I2C_ADDRESS << 1) | 0);
    i2c_transmit_byte(reg);
    i2c_start_signal();
    i2c_transmit_byte((MPU_I2C_ADDRESS << 1) | 1);

    for (uint8_t i = 0; i < byte_amount - 1; i++)
    {
        buffer[i] = i2c_read_byte();
    }
    if (byte_amount > 0)
    {
        buffer[byte_amount - 1] = i2c_read_last_byte();
    }

    i2c_release_bus();
}

void configure_mpu_for_gyro(void)
{
    _delay_ms(70);
    set_mpu_register_value(0x6B, 0x01);
    _delay_ms(30);
    set_mpu_register_value(0x1A, 0x03);
    set_mpu_register_value(0x1B, 0x00);
}

void calculate_gyro_z_offset(void)
{
    int32_t sum = 0;

    for (int i = 0; i < 500; i++)
    {
        uint8_t b[2];
        read_bytes_from_mpu_registers(0x47, b, 2);
        int16_t gyro_z_axis = (b[0] << 8) | b[1]; // one signed 16-bit value

        sum += gyro_z_axis;
        _delay_ms(1);
    }

    gyro_z_axis_offset = (float)sum / 500.0f;
}

void update_yaw_angle_from_gyro(void)
{
    uint32_t time_since_startup = get_ms_since_startup();

    if (imu_previous_time == 0)
    {
        imu_previous_time = time_since_startup;
        return;
    }

    uint32_t time_since_last_update = time_since_startup - imu_previous_time;
    if (time_since_last_update < 1)
        return;

    float dt = time_since_last_update * 0.001f;
    imu_previous_time = time_since_startup;

    uint8_t b[2];
    read_bytes_from_mpu_registers(0x47, b, 2);
    int16_t gz_raw = (b[0] << 8) | b[1];
    float gyro_z_rate_deg_per_sec = ((float)gz_raw - gyro_z_axis_offset) / 131.0f;

    if (fabsf(gyro_z_rate_deg_per_sec) < GYRO_NOISE_THRESHOLD)
        gyro_z_rate_deg_per_sec = 0.0f;

    yaw_angle += gyro_z_rate_deg_per_sec * dt;
}
