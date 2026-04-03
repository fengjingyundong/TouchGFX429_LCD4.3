#include "sdram.h"

#include "FreeRTOS.h"
#include "cmsis_os.h"
#include "main.h"
#include "task.h"
#include "usart.h"

// uint16_t testsram[250000] __attribute__((at(0XC0000000))); // 测试用数组

/*************************************************************************/
// 向SDRAM发送命令
// bankx:0,向BANK5上面的SDRAM发送指令
//       1,向BANK6上面的SDRAM发送指令
// cmd:指令(0,正常模式/1,时钟配置使能/2,预充电所有存储区/3,自动刷新/4,加载模式寄存器/5,自刷新/6,掉电)
// refresh:自刷新次数
// regval:模式寄存器的定义
// 返回值:0,正常;1,失败.
uint8_t SDRAM_Send_Cmd(uint8_t bankx, uint8_t cmd, uint8_t refresh, uint16_t regval)
{
    uint32_t target_bank = 0;
    FMC_SDRAM_CommandTypeDef Command;

    if (bankx == 0)
        target_bank = FMC_SDRAM_CMD_TARGET_BANK1;
    else if (bankx == 1)
        target_bank = FMC_SDRAM_CMD_TARGET_BANK2;
    Command.CommandMode = cmd;                                       // 命令
    Command.CommandTarget = target_bank;                             // 目标SDRAM存储区域
    Command.AutoRefreshNumber = refresh;                             // 自刷新次数
    Command.ModeRegisterDefinition = regval;                         // 要写入模式寄存器的值
    if (HAL_SDRAM_SendCommand(&hsdram1, &Command, 0X1000) == HAL_OK) // 向SDRAM发送命令
    {
        return 0;
    } else
        return 1;
}

// 在指定地址(WriteAddr+Bank5_SDRAM_ADDR)开始,连续写入n个字节.
// pBuffer:字节指针
// WriteAddr:要写入的地址
// n:要写入的字节数
void FMC_SDRAM_WriteBuffer(uint8_t* pBuffer, uint32_t WriteAddr, uint32_t n)
{
    for (; n != 0; n--) {
        *(volatile uint8_t*)(Bank1_SDRAM_ADDR + WriteAddr) = *pBuffer;
        WriteAddr++;
        pBuffer++;
    }
}

// 在指定地址((WriteAddr+Bank5_SDRAM_ADDR))开始,连续读出n个字节.
// pBuffer:字节指针
// ReadAddr:要读出的起始地址
// n:要写入的字节数
void FMC_SDRAM_ReadBuffer(uint8_t* pBuffer, uint32_t ReadAddr, uint32_t n)
{
    for (; n != 0; n--) {
        *pBuffer++ = *(volatile uint8_t*)(Bank1_SDRAM_ADDR + ReadAddr);
        ReadAddr++;
    }
}

/*************************************************************************/
// 发送SDRAM初始化序列
void SDRAM_Initialization_Sequence(SDRAM_HandleTypeDef* hsdram)
{
    volatile uint32_t count = 20000;

    uint32_t temp = 0;
    // SDRAM控制器初始化完成以后还需要按照如下顺序初始化SDRAM
    SDRAM_Send_Cmd(0, FMC_SDRAM_CMD_CLK_ENABLE, 1, 0); // 时钟配置使能
    while (count--) {
        __NOP();
    } // 至少延时200us
    SDRAM_Send_Cmd(0, FMC_SDRAM_CMD_PALL, 1, 0);             // 对所有存储区预充电
    SDRAM_Send_Cmd(0, FMC_SDRAM_CMD_AUTOREFRESH_MODE, 8, 0); // 设置自刷新次数
    // 配置模式寄存器,SDRAM的bit0~bit2为指定突发访问的长度，
    // bit3为指定突发访问的类型，bit4~bit6为CAS值，bit7和bit8为运行模式
    // bit9为指定的写突发模式，bit10和bit11位保留位
    temp = (uint32_t)SDRAM_MODEREG_BURST_LENGTH_4 |      // 设置突发长度:1(可以是1/2/4/8)
        SDRAM_MODEREG_BURST_TYPE_SEQUENTIAL |            // 设置突发类型:连续(可以是连续/交错)
        SDRAM_MODEREG_CAS_LATENCY_3 |                    // 设置CAS值:3(可以是2/3)
        SDRAM_MODEREG_OPERATING_MODE_STANDARD |          // 设置操作模式:0,标准模式
        SDRAM_MODEREG_WRITEBURST_MODE_SINGLE;            // 设置突发写模式:1,单点访问
    SDRAM_Send_Cmd(0, FMC_SDRAM_CMD_LOAD_MODE, 1, temp); // 设置SDRAM的模式寄存器
}

/*************************************************************************/
// SDRAM内存测试
void fsmc_sdram_test(void)
{
    uint32_t i = 0;
    uint32_t temp = 0;
    uint32_t sval = 0; // 在地址0读到的数据
    // 每隔16K字节,写入一个数据,总共写入2048个数据,刚好是32M字节
    for (i = 0; i < 32 * 1024 * 1024; i += 16 * 1024) {
        *(volatile uint32_t*)(Bank1_SDRAM_ADDR + i) = temp;
        temp++;
    }
    // 依次读出之前写入的数据,进行校验
    for (i = 0; i < 32 * 1024 * 1024; i += 16 * 1024) {
        temp = *(volatile uint32_t*)(Bank1_SDRAM_ADDR + i);
        if (i == 0)
            sval = temp;
        else if (temp <= sval)
            break;
        osDelay(1);                                                          // 后面读出的数据一定要比第一次读到的数据大.
        printf("SDRAM Capacity:%dKB\r\n", (uint16_t)(temp - sval + 1) * 16); // 打印SDRAM容量
    }
}
