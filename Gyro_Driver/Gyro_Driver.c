/**
 * @file    Gyro_Driver.c
 * @brief   Minimal SPI driver for the L3GD20 gyroscope on the STM32F429I-DISC1 (ECEN 3753, Lab 2).
 *
 * Written for ECEN 3753 Real-Time Operating Systems, CU Boulder, Spring 2027. Do not change this file.
 * Register meanings: L3GD20 datasheet, DocID022116 Rev 2, section 7 (decoding the values written
 * below is part of Lab 2).
 */
#include "Gyro_Driver.h"

extern SPI_HandleTypeDef hspi5;

/* Result of the most recent SPI transfer. */
static HAL_StatusTypeDef last_status = HAL_OK;

/* Values written by Gyro_Config_Regs(); see datasheet sections 7.2, 7.5, 7.6 and 7.12. */
#define CTRL_REG1_VALUE      0x1AU
#define CTRL_REG4_VALUE      0x10U
#define CTRL_REG5_VALUE      0xC0U
#define FIFO_CTRL_VALUE      0x00U
#define CTRL_REG1_PD         (1U << 3)
#define CTRL_REG5_BOOT       (1U << 7)
#define POWER_ON_DELAY_MS    100U

/* One complete write frame: command byte, then the value. */
static void gyro_write(uint8_t reg, uint8_t value)
{
    uint8_t cmd = (uint8_t)(GYRO_WRITE | reg);

    Gyro_Slave_Enable();
    Gyro_Transmit_Data(&cmd);
    Gyro_Transmit_Data(&value);
    Gyro_Slave_Disable();
}

/* One complete read frame: command byte, then one byte back. */
static uint8_t gyro_read(uint8_t reg)
{
    uint8_t cmd = (uint8_t)(GYRO_READ | reg);
    uint8_t value = 0U;

    Gyro_Slave_Enable();
    Gyro_Transmit_Data(&cmd);
    Gyro_Receive_Data(&value);
    Gyro_Slave_Disable();
    return value;
}

void Gyro_Init(void)
{
    Gyro_Slave_Disable();            /* start with the chip select released */
    Gyro_Power_On();
    HAL_Delay(POWER_ON_DELAY_MS);
    Gyro_Config_Regs();
    Gyro_Reboot();
}

void Gyro_Power_On(void)
{
    uint8_t ctrl1 = gyro_read(CTRL_REG1);
    gyro_write(CTRL_REG1, (uint8_t)(ctrl1 | CTRL_REG1_PD));
}

void Gyro_Reboot(void)
{
    uint8_t ctrl5 = gyro_read(CTRL_REG5);
    gyro_write(CTRL_REG5, (uint8_t)(ctrl5 | CTRL_REG5_BOOT));
}

void Gyro_Config_Regs(void)
{
    gyro_write(CTRL_REG1, CTRL_REG1_VALUE);
    gyro_write(CTRL_REG4, CTRL_REG4_VALUE);
    gyro_write(CTRL_REG5, CTRL_REG5_VALUE);
    gyro_write(FIFO_CTRL_REG, FIFO_CTRL_VALUE);
}

int16_t Gyro_Get_Velocity(void)
{
    /* Read OUT_Y_L and OUT_Y_H in one frame: MS bit set, so the address auto-increments. */
    uint8_t cmd = (uint8_t)(GYRO_READ | MS_BIT | OUT_Y_L);
    uint8_t low = 0U;
    uint8_t high = 0U;

    Gyro_Slave_Enable();
    Gyro_Transmit_Data(&cmd);
    Gyro_Receive_Data(&low);
    Gyro_Receive_Data(&high);
    Gyro_Slave_Disable();

    return (int16_t)(((uint16_t)high << 8) | low);
}

void Gyro_HAL_Check(void)
{
    if (last_status != HAL_OK)
    {
        while (1)
        {
            /* An SPI transfer failed: inspect last_status and hspi5 in the debugger. */
        }
    }
}

void Gyro_Slave_Enable(void)
{
    HAL_GPIO_WritePin(CS_PORT, CS_PIN, GPIO_PIN_RESET);
}

void Gyro_Slave_Disable(void)
{
    HAL_GPIO_WritePin(CS_PORT, CS_PIN, GPIO_PIN_SET);
}

void Gyro_Transmit_Data(uint8_t *tx_buff)
{
    last_status = HAL_SPI_Transmit(&hspi5, tx_buff, 1U, TIMEOUT);
    Gyro_HAL_Check();
}

void Gyro_Receive_Data(uint8_t *rx_buff)
{
    last_status = HAL_SPI_Receive(&hspi5, rx_buff, 1U, TIMEOUT);
    Gyro_HAL_Check();
}
