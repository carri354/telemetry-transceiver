
#ifndef CAN_H
#define CAN_H

#include "main.h"
#include <stdint.h>
#include <stdio.h>

#include "scout_conf.h"

#define SPI_CS_PIN SPI1_CS_Pin
#define SPI_CS_PORT SPI1_CS_GPIO_Port

/* request bytes */
#define READ_STAT 0xA0
#define CANSTAT_OPMOD_MASK 0xE0 // used to mask for current op mode from CANSTAT

/* SPI Instruction Sets */
#define CAN_INST_RESET          0xC0
#define CAN_INST_READ           0x03
#define CAN_INST_WRITE          0x02
#define CAN_INST_READ_STATUS    0xA0
#define CAN_INST_RX_STATUS      0xB0
#define CAN_INST_BIT_MODIFY     0x05
#define CAN_INST_READ_RX0_BUFFER 0x90
#define CAN_INST_READ_RX1_BUFFER 0x94

#define CANINTF_RX0IF 0x01
#define CANINTF_RX1IF 0x02

/* bit timing */
#define CNF1 0x2A
#define CNF2 0x29
#define CNF3 0x28
#define PRESCALER 0x04
#define PRSEG 0x05
#define PS1 0x08
#define PS2 0x02

/* Register addresses */
#define REG_BFPCTRL 0x0C
#define REG_TXRTSCTRL 0x0D
#define REG_CANSTAT 0x0E
#define REG_CANCTRL 0x0F
#define REG_TEC 0x1C
#define REG_REC 0x1D
#define REG_CNF3 0x28
#define REG_CNF2 0x29
#define REG_CNF1 0x2A
#define REG_CANINTE 0x2B
#define REG_CANINTF 0x2C
#define REG_EFLG 0x2D
#define REG_TXB0CTRL 0x30
#define REG_TXB1CTRL 0x40
#define REG_TXB2CTRL 0x50
#define REG_RXB0CTRL 0x60
#define REG_RXB1CTRL 0x70

/* Masks for Modes */
#define MASK_REQOP_CONFIG 0x80
#define MASK_REQOP_NORMAL 0x00
#define MASK_REQOP_SLEEP 0x20
#define MASK_REQOP_LOOPBACK 0x40
#define MASK_REQOP_LISTEN 0x60

typedef enum {
    MODE_CAN_NORMAL,
    MODE_CAN_SLEEP,
    MODE_CAN_LOOPBACK,
    MODE_CAN_LISTEN,
    MODE_CAN_CONFIG
} CAN_Modes_t;

typedef enum {
    CAN_OK,
    CAN_SPI_ERROR,
    CAN_TIMEOUT,
    CAN_INVALID_MODE,
    CAN_INVALID_ARG,
    CAN_CONFIG_ERROR,
    CAN_NO_MESSAGE
} CAN_Status_t;

CAN_Status_t CAN_ReadStatus(uint8_t * result);
CAN_Status_t CAN_ReadRegister(uint8_t address, uint8_t * result);
CAN_Status_t CAN_WriteRegister(uint8_t address, uint8_t data);
CAN_Status_t CAN_BitModify(uint8_t address, uint8_t data, uint8_t mask);
CAN_Status_t CAN_Reset(void);
CAN_Status_t CAN_InitBitTiming(void);
CAN_Status_t CAN_ChangeModes(CAN_Modes_t mode);
CAN_Status_t CAN_Init(void);
CAN_Status_t CAN_ReadRxBuffer(uint8_t * rxb0, uint8_t * rxb1, uint8_t * msgCount);

#endif /* CAN_H */
