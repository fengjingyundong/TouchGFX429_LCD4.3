#include "gt1151.h"
#include "dwt.h"
#include "gpio.h"
#include "i2c_soft.h"
#include "usart.h"
#include "string.h"

static void gt1151_HardwareReset(void);                                        /* GT1151 硬件复位 */
static uint8_t gt1151_writeRegister(uint16_t reg, uint8_t* buf, uint16_t len); /* GT1151 写寄存器 */
static void gt1151_readRegister(uint16_t reg, uint8_t* buf, uint16_t len);     /* GT1151 读寄存器 */
static void gt1151_getTouchPID(uint8_t* pid);                                  /* GT1151 获取 PID */
static void gt1151_softwareReset(void);                                        /* GT1151 软件复位 */

/******************************************************************************************/
/* gt1151 - T_RST 复位引脚 */
static void gt1151_ResetPinWrite(uint8_t val)
{
    if (val) {
        HAL_GPIO_WritePin(T_RST_GPIO_Port, T_RST_Pin, GPIO_PIN_SET);
    } else {
        HAL_GPIO_WritePin(T_RST_GPIO_Port, T_RST_Pin, GPIO_PIN_RESET);
    }
}

/* gt1151 - T_INT 中断引脚 */
static void gt1151_IntPinWrite(uint8_t val)
{
    if (val) {
        HAL_GPIO_WritePin(T_INT_GPIO_Port, T_INT_Pin, GPIO_PIN_SET);
    } else {
        HAL_GPIO_WritePin(T_INT_GPIO_Port, T_INT_Pin, GPIO_PIN_RESET);
    }
}

/******************************************************************************************/
/* gt1151 硬件复位 */
static void gt1151_HardwareReset(void)
{

    GPIO_InitTypeDef GPIO_InitStruct = { 0 };

    /*Configure GPIO pin : T_INT_Pin */
    GPIO_InitStruct.Pin = T_INT_Pin;
    GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
    GPIO_InitStruct.Pull = GPIO_NOPULL;
    HAL_GPIO_Init(T_INT_GPIO_Port, &GPIO_InitStruct);

    gt1151_ResetPinWrite(0); // 拉低 T_RST 引脚
    gt1151_IntPinWrite(0);   // 拉低 T_INT 引脚
    gt1151_IntPinWrite(1);   // 拉低 T_INT 引脚
    DWT_Delay_ms(1);         // 延时 10ms
    gt1151_ResetPinWrite(1); // 拉高 T_RST 引脚
    DWT_Delay_ms(10);        // 延时 10ms

    /*Configure GPIO pin : T_INT_Pin */
    GPIO_InitStruct.Pin = T_INT_Pin;
    GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
    GPIO_InitStruct.Pull = GPIO_PULLUP;
    HAL_GPIO_Init(T_INT_GPIO_Port, &GPIO_InitStruct);

    DWT_Delay_ms(100);
}

/* GT1151 软件复位 */
static void gt1151_softwareReset(void)
{
    uint8_t dat;

    dat = 0x02;
    gt1151_writeRegister(TOUCH_REG_CTRL, &dat, 1); /* 写入控制寄存器，触发软件复位 */
    DWT_Delay_ms(10);

    dat = 0x00;
    gt1151_writeRegister(TOUCH_REG_CTRL, &dat, 1); /* 写入控制寄存器，触发软件复位 */
}

/******************************************************************************************/
/* gt1151 - 写入 lcd 触摸寄存器 */
static uint8_t gt1151_writeRegister(uint16_t reg, uint8_t* buf, uint16_t len)
{

    uint16_t index;
    uint8_t ret;

    i2c_Start();
    i2c_softWriteByte(TOUCH_IIC_ADDR_W); /* GT1151 I2C 地址 + 写位 */
    i2c_softWriteByte(reg >> 8);         /* 寄存器地址高字节 */
    i2c_softWriteByte(reg & 0xFF);       /* 寄存器地址低字节 */

    for (index = 0; index < len; index++) {
        ret = i2c_softWriteByte(buf[index]);
        if (ret != 0) {
            i2c_Stop();
            return ret; /* 写入失败，返回错误码 */
        }
    }
    i2c_Stop();
    return 0; /* 写入成功 */
}

/* gt1151 - 读取 lcd 触摸寄存器 */
static void gt1151_readRegister(uint16_t reg, uint8_t* buf, uint16_t len)
{
    i2c_Start();
    i2c_softWriteByte(TOUCH_IIC_ADDR_W); /* GT1151 I2C 地址 + 写位 */
    i2c_softWriteByte(reg >> 8);         /* 寄存器地址高字节 */
    i2c_softWriteByte(reg & 0xFF);       /* 寄存器地址低字节 */

    i2c_Start();
    i2c_softWriteByte(TOUCH_IIC_ADDR_R); /* GT1151 I2C 地址 + 读位 */
    for (int i = 0; i < len; i++) {
        buf[i] = i2c_softReadByte(
            i < (len - 1) ? 1 : 0); /* 读取数据，最后一个字节读取后发送 NACK */
    }
    i2c_Stop();
}
/******************************************************************************************/
/* gt1151 - 获取触摸屏 PID */
static void gt1151_getTouchPID(uint8_t* pid)
{
    gt1151_readRegister(TOUCH_REG_PID, pid, 4);
    pid[4] = '\0';
}

/* gt1151 - 初始化 */
uint8_t gt1151_Init(void)
{
    uint8_t pid[5] = { 0 };

    gt1151_HardwareReset();  /* gt1151 硬件复位 */
    i2c_Init();              /* i2c - 初始化 */
    gt1151_getTouchPID(pid); /* 读取 GT1151 PID，确认通信正常 */

    if (strcmp((char*)pid, "1158") != 0) {
        printf("lcd gt1151 read Error!\r\n");
        return 1; /* 错误 */
    }
    printf("GT1151 PID: %c%c%c%c\n", pid[0], pid[1], pid[2], pid[3]);

    gt1151_softwareReset(); /* GT1151 软件复位，确保进入正常工作状态 */

    return 0;
}

/* gt1151 - 触摸扫描 */
uint8_t gt1151_Scan(StructTouchPoint_t* touchPoint, uint8_t pointNum)
{
    uint8_t tp_info;
    uint8_t tp_cnt;
    uint8_t point_index;
    uint8_t tpn_info[6];
    StructTouchPoint_t point_raw;

    if (pointNum == 0 || pointNum > TOUCH_TP_MAX) {
        return 0; /* 无效的触点数量 */
    }

    for (point_index = 0; point_index < pointNum; point_index++) {
        if (&touchPoint[point_index] == NULL) {
            return 0; /* 无效的触点指针 */
        }
    }

    gt1151_readRegister(TOUCH_REG_TPINFO, &tp_info, sizeof(tp_info)); /* 读取触摸状态寄存器 */

    if ((tp_info & TPINFO_MASK_STA) == TPINFO_MASK_STA) {
        tp_cnt = tp_info & TPINFO_MASK_CNT; /* 获取当前触摸点数量 */
        tp_cnt = (pointNum < tp_cnt) ? pointNum : tp_cnt;

        for (point_index = 0; point_index < tp_cnt; point_index++) {
            gt1151_readRegister(TOUCH_REG_TP1 + point_index * 8, tpn_info, sizeof(tpn_info)); /* 读取触摸点数据寄存器 */

            point_raw.x = (uint16_t)(tpn_info[1] << 8) | tpn_info[0];
            point_raw.y = (uint16_t)(tpn_info[3] << 8) | tpn_info[2];
            point_raw.size = (uint16_t)(tpn_info[5] << 8) | tpn_info[4];

            touchPoint[point_index].x = point_raw.x;
            touchPoint[point_index].y = point_raw.y;
            touchPoint[point_index].size = point_raw.size;
            touchPoint[point_index].flag = 0x01; /* 标记触点数据有效 */
        }
        tp_info = 0;
        gt1151_writeRegister(TOUCH_REG_TPINFO, &tp_info, sizeof(tp_info)); /* 写入触摸状态寄存器，清除触摸状态 */
        return tp_cnt;                                                     /* 返回当前触摸点数量 */
    } else {
        for (point_index = 0; point_index < pointNum; point_index++) {
            touchPoint[point_index].flag = 0x00; /* 标记触点数据无效 */
        }
        return 0;
    }
}

/******************************************************************************************/
