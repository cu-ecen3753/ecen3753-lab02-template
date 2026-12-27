/**
 * @file    Gyro_Driver.h
 * @brief   Minimal SPI driver for the L3GD20 gyroscope on the STM32F429I-DISC1 (ECEN 3753, Lab 2).
 *
 * Written for ECEN 3753 Real-Time Operating Systems, CU Boulder, Spring 2027.
 * Do not change this file: write your own gyroscope code in Application_Code.c and Application_Code.h.
 *
 * Reference: STMicroelectronics L3GD20 datasheet, DocID022116 Rev 2: section 5.2 (SPI bus interface)
 * and section 7 (register description, Table 17 register address map).
 *
 * Requirements: STM32CubeMX generates the SPI5 handle hspi5 (SPI5 in Full-Duplex Master mode) and
 * configures the chip-select pin below as a GPIO output.
 */
#ifndef GYRO_DRIVER_H
#define GYRO_DRIVER_H

#include "stm32f4xx_hal.h"
#include <stdint.h>

/* First byte of every SPI frame: bit 7 = RW (1: read), bit 6 = MS (1: auto-increment the address). */
#define GYRO_READ      (1U << 7)
#define GYRO_WRITE     (0U << 7)
#define MS_BIT         (1U << 6)

/* Register addresses (datasheet Table 17). */
#define WHO_AM_I_REG   0x0FU
#define CTRL_REG1      0x20U
#define CTRL_REG4      0x23U
#define CTRL_REG5      0x24U
#define OUT_Y_L        0x2AU
#define OUT_Y_H        0x2BU
#define FIFO_CTRL_REG  0x2EU

/* Chip select of the gyroscope (board schematic MB1075). */
#define CS_PORT        GPIOC
#define CS_PIN         GPIO_PIN_1

/* SPI timeout for one byte, in milliseconds. */
#define TIMEOUT        1000U

/** Power the gyroscope on, configure it and reload its trimming values. Call once after MX_SPI5_Init(). */
void Gyro_Init(void);
/** Leave power-down mode (set the PD bit of CTRL_REG1, keep the other bits). */
void Gyro_Power_On(void);
/** Reload the gyroscope's internal trimming values (set the BOOT bit of CTRL_REG5). */
void Gyro_Reboot(void);
/** Write the driver's configuration to CTRL_REG1, CTRL_REG4, CTRL_REG5 and FIFO_CTRL_REG. */
void Gyro_Config_Regs(void);
/** Read the Y-axis angular rate: the raw signed count from OUT_Y_L and OUT_Y_H (not yet in dps). */
int16_t Gyro_Get_Velocity(void);
/** Stop in an endless loop if the last SPI transfer failed, so the debugger shows where. */
void Gyro_HAL_Check(void);
/** Drive the chip select low: the gyroscope listens. */
void Gyro_Slave_Enable(void);
/** Drive the chip select high: end of the SPI frame. */
void Gyro_Slave_Disable(void);
/** Send one byte (*tx_buff) on SPI5. Call between Gyro_Slave_Enable() and Gyro_Slave_Disable(). */
void Gyro_Transmit_Data(uint8_t *tx_buff);
/** Receive one byte into *rx_buff on SPI5. Call between Gyro_Slave_Enable() and Gyro_Slave_Disable(). */
void Gyro_Receive_Data(uint8_t *rx_buff);

#endif /* GYRO_DRIVER_H */
