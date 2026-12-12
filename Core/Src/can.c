/*
 * can.c
 *
 *  Created on: Nov 16, 2026
 *      Author: carri
 */



#include "can.h"
#include "gpio.h"
#include "main.h"
#include "spi.h"
#include "stm32wl55xx.h"
#include "stm32wlxx_hal_def.h"
#include "stm32wlxx_hal_gpio.h"
#include "stm32wlxx_hal_spi.h"
#include <stdint.h>
#include <string.h>

CAN_Status_t CAN_Init(void) {
    CAN_Status_t status = CAN_Reset();
    if (status != CAN_OK) return status;

    HAL_Delay(100);

    uint8_t canstat = 0;
    status = CAN_ReadRegister(REG_CANSTAT, &canstat);
    if (status != CAN_OK) return status;
    if ((canstat & CANSTAT_OPMOD_MASK) != MASK_REQOP_CONFIG) return CAN_CONFIG_ERROR;

    status = CAN_WriteRegister(REG_RXB0CTRL, 0x64);
    if (status != CAN_OK) return status;

    status = CAN_WriteRegister(REG_RXB1CTRL, 0x60);
    if (status != CAN_OK) return status;

    // Enable RXB0 and RXB1 interrupts
    status = CAN_BitModify(REG_CANINTE, 0x03, 0x03);
    if (status != CAN_OK) return status;

    status = CAN_InitBitTiming();
    if (status != CAN_OK) return status;

    status = CAN_ChangeModes(MODE_CAN_NORMAL);
    return status;
}

CAN_Status_t CAN_ReadStatus(uint8_t * result) {
    if (result == NULL) return CAN_INVALID_ARG;

    uint8_t tx[2] = {CAN_INST_READ_STATUS, 0x00};
    uint8_t rx[2] = {0};

    HAL_GPIO_WritePin(SPI_CS_PORT, SPI_CS_PIN, GPIO_PIN_RESET);
    HAL_StatusTypeDef status = HAL_SPI_TransmitReceive(&hspi1, tx, rx, 2, 100);
    HAL_GPIO_WritePin(SPI_CS_PORT, SPI_CS_PIN, GPIO_PIN_SET);

    if (status != HAL_OK) return CAN_SPI_ERROR;

    *result = rx[1];
    return CAN_OK;
}

CAN_Status_t CAN_ReadRegister(uint8_t address, uint8_t * result) {
    if (result == NULL) return CAN_INVALID_ARG;

    uint8_t tx[3] = {CAN_INST_READ, address, 0x00};
    uint8_t rx[3] = {0};

    HAL_GPIO_WritePin(SPI_CS_PORT, SPI_CS_PIN, GPIO_PIN_RESET);
    HAL_StatusTypeDef status = HAL_SPI_TransmitReceive(&hspi1, tx, rx, 3, 100);
    HAL_GPIO_WritePin(SPI_CS_PORT, SPI_CS_PIN, GPIO_PIN_SET);

    if (status != HAL_OK) return CAN_SPI_ERROR;

    *result = rx[2];
    return CAN_OK;
}

CAN_Status_t CAN_WriteRegister(uint8_t address, uint8_t data) {
    uint8_t tx[3] = {CAN_INST_WRITE, address, data};

    HAL_GPIO_WritePin(SPI_CS_PORT, SPI_CS_PIN, GPIO_PIN_RESET);
    HAL_StatusTypeDef status = HAL_SPI_Transmit(&hspi1, tx, 3, 100);
    HAL_GPIO_WritePin(SPI_CS_PORT, SPI_CS_PIN, GPIO_PIN_SET);

    if (status != HAL_OK) return CAN_SPI_ERROR;
    return CAN_OK;
}

CAN_Status_t CAN_BitModify(uint8_t address, uint8_t data, uint8_t mask) {
    uint8_t tx[4] = {CAN_INST_BIT_MODIFY, address, mask, data & mask};

    HAL_GPIO_WritePin(SPI_CS_PORT, SPI_CS_PIN, GPIO_PIN_RESET);
    HAL_StatusTypeDef status = HAL_SPI_Transmit(&hspi1, tx, 4, 100);
    HAL_GPIO_WritePin(SPI_CS_PORT, SPI_CS_PIN, GPIO_PIN_SET);

    if (status != HAL_OK) return CAN_SPI_ERROR;
    return CAN_OK;
}

CAN_Status_t CAN_Reset(void) {
    uint8_t tx = 0xC0;

    HAL_GPIO_WritePin(SPI_CS_PORT, SPI_CS_PIN, GPIO_PIN_RESET);
    HAL_StatusTypeDef status = HAL_SPI_Transmit(&hspi1, &tx, 1, 100);
    HAL_GPIO_WritePin(SPI_CS_PORT, SPI_CS_PIN, GPIO_PIN_SET);

    if (status != HAL_OK) return CAN_SPI_ERROR;
    return CAN_OK;
}

CAN_Status_t CAN_InitBitTiming(void) {
    uint8_t cnf1 = 0x01;
    uint8_t cnf2 = 0xBC;
    uint8_t cnf3 = 0x01;

    uint8_t status = CAN_WriteRegister(REG_CNF1, cnf1);
    if (status != CAN_OK) return status;

    status = CAN_WriteRegister(REG_CNF2, cnf2);
    if (status != CAN_OK) return status;

    status = CAN_WriteRegister(REG_CNF3, cnf3);
    if (status != CAN_OK) return status;

    return CAN_OK;
}

CAN_Status_t CAN_ChangeModes(CAN_Modes_t mode) {
    uint8_t reg;

    switch (mode) {
        case MODE_CAN_NORMAL:
            reg = MASK_REQOP_NORMAL;
            break;
        case MODE_CAN_SLEEP:
            reg = MASK_REQOP_SLEEP;
            break;
        case MODE_CAN_LOOPBACK:
            reg = MASK_REQOP_LOOPBACK;
            break;
        case MODE_CAN_LISTEN:
            reg = MASK_REQOP_LISTEN;
            break;
        case MODE_CAN_CONFIG:
            reg = MASK_REQOP_CONFIG;
            break;
        default:
            reg = MASK_REQOP_NORMAL;
            break;
    }

    CAN_Status_t status = CAN_BitModify(REG_CANCTRL, reg, CANSTAT_OPMOD_MASK);
    if (status != CAN_OK) return CAN_CONFIG_ERROR;

    HAL_Delay(100);

    uint8_t canstat = 0;
    status = CAN_ReadRegister(REG_CANSTAT, &canstat);
    if (status != CAN_OK) return status;

    if ((canstat & CANSTAT_OPMOD_MASK) == reg) return CAN_OK;

    return CAN_TIMEOUT;
}


static CAN_Status_t CAN_ReadSingleRxBuffer(uint8_t inst, uint8_t * buffer) {
    if (buffer == NULL) return CAN_INVALID_ARG;

    uint8_t tx[14] = {0};
    uint8_t rx[14] = {0};

    tx[0] = inst;
    HAL_GPIO_WritePin(SPI_CS_PORT, SPI_CS_PIN, GPIO_PIN_RESET);
    HAL_StatusTypeDef status = HAL_SPI_TransmitReceive(&hspi1, tx, rx, 14, 100);
    HAL_GPIO_WritePin(SPI_CS_PORT, SPI_CS_PIN, GPIO_PIN_SET);

    if (status != HAL_OK) return CAN_SPI_ERROR;
    memcpy(buffer, &rx[1], 13);
    return CAN_OK;
}

CAN_Status_t CAN_ReadRxBuffer(uint8_t * rxb0, uint8_t * rxb1, uint8_t * msgCount) {
    if (rxb0 == NULL || rxb1 == NULL || msgCount == NULL) return CAN_INVALID_ARG;

    uint8_t canintf = 0;
    CAN_Status_t status = CAN_ReadRegister(REG_CANINTF, &canintf);

    *msgCount = 0;

    if (canintf & CANINTF_RX0IF) {
        status = CAN_ReadSingleRxBuffer(CAN_INST_READ_RX0_BUFFER, rxb0);

        if (status != CAN_OK) return status;
        (*msgCount)++;
    }

    if (canintf & CANINTF_RX1IF) {
        status = CAN_ReadSingleRxBuffer(CAN_INST_READ_RX1_BUFFER, rxb1);

        if (status != CAN_OK) return status;
        (*msgCount)++;
    }

    if (*msgCount == 0) return CAN_NO_MESSAGE;

    return CAN_OK;
}
