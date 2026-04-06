#include "i2c_soft.h"
#include "dwt.h"
#include "gpio.h"

/******************************************************************************************/

static void i2c_sendAck(void);    /* i2c - 发送 ACK */
static void i2c_sendNack(void);   /* i2c - 发送 NACK */
static uint8_t i2c_waitAck(void); /* i2c - 等待应答信号 */

static void i2c_sdaWrite(uint8_t val); /* i2c SDA 电平控制 */
static uint8_t i2c_sdaRead(void);      /* i2c SDA 读取状态 */
static void i2c_sclWrite(uint8_t val); /* i2c SCL 电平控制 */
static void i2c_softDelay(void);       /* i2c 延时函数 */
/******************************************************************************************/
/* i2c - 发送一个字节 */
uint8_t i2c_softWriteByte(uint8_t byte) {
  uint8_t i, ack;

  for (i = 0; i < 8; i++) {
    i2c_sclWrite(0);
    i2c_softDelay();

    i2c_sdaWrite((byte & 0x80) ? 1 : 0);
    byte <<= 1;

    i2c_softDelay();
    i2c_sclWrite(1);
    i2c_softDelay();
  }

  ack = i2c_waitAck(); /*  读取 ACK */

  return ack;
}

/* i2c - 读取一个字节 */
uint8_t i2c_softReadByte(uint8_t ack) {
  uint8_t i, byte = 0;

  i2c_sdaWrite(1);
  for (i = 0; i < 8; i++) {
    byte <<= 1;

    i2c_sclWrite(0);
    i2c_softDelay();

    i2c_sclWrite(1);
    i2c_softDelay();

    if (i2c_sdaRead()) {
      byte |= 0x01;
    }
  }

  if (ack == 0) {
    i2c_sendNack(); /* 发送 NACK */
  } else {
    i2c_sendAck(); /* 发送 ACK */
  }

  return byte;
}

/******************************************************************************************/
/* i2c SDA - 电平控制 */
static void i2c_sdaWrite(uint8_t val) {
  if (val == 0) {
    HAL_GPIO_WritePin(T_SDA_GPIO_Port, T_SDA_Pin, GPIO_PIN_RESET);
  } else {
    HAL_GPIO_WritePin(T_SDA_GPIO_Port, T_SDA_Pin, GPIO_PIN_SET);
  }
}

/* i2c SDA - 读取状态 */
static uint8_t i2c_sdaRead(void) {
  uint8_t val;
  val = HAL_GPIO_ReadPin(T_SDA_GPIO_Port, T_SDA_Pin);
  return val;
}

/* i2c SCL - 电平控制 */
static void i2c_sclWrite(uint8_t val) {
  if (val == 0) {
    HAL_GPIO_WritePin(T_SCL_GPIO_Port, T_SCL_Pin, GPIO_PIN_RESET);
  } else {
    HAL_GPIO_WritePin(T_SCL_GPIO_Port, T_SCL_Pin, GPIO_PIN_SET);
  }
}

/* i2c - 延时函数 */
static void i2c_softDelay(void) { DWT_Delay_us(2); }

/******************************************************************************************/
/* i2c - 初始化 */
void i2c_Init(void) {
  i2c_sdaWrite(1);
  i2c_sclWrite(1);

  i2c_Stop(); /* 发送停止信号，确保 i2c 总线处于空闲状态 */
}

/* i2c - 发送起始信号 */
void i2c_Start(void) {
  i2c_sdaWrite(1);
  i2c_sclWrite(1);
  i2c_softDelay();
  i2c_sdaWrite(0);
  i2c_softDelay();
  i2c_sclWrite(0);
  i2c_softDelay();
}

/* i2c - 发送停止信号 */
void i2c_Stop(void) {
  i2c_sdaWrite(0);
  i2c_softDelay();
  i2c_sclWrite(1);
  i2c_softDelay();
  i2c_sdaWrite(1);
  i2c_softDelay();
}

/******************************************************************************************/
/* i2c - 发送 ACK */
static void i2c_sendAck(void) {
  i2c_sclWrite(0);
  i2c_sdaWrite(0);
  i2c_softDelay();
  i2c_sclWrite(1);
  i2c_softDelay();
  i2c_sclWrite(0);
  i2c_softDelay();
  i2c_sdaWrite(1);
  i2c_softDelay();
}

/* i2c - 发送 NACK */
static void i2c_sendNack(void) {
  i2c_sclWrite(0);
  i2c_sdaWrite(1);
  i2c_softDelay();
  i2c_sclWrite(1);
  i2c_softDelay();
  i2c_sclWrite(0);
  i2c_softDelay();
}

/* i2c - 等待应答信号 */
static uint8_t i2c_waitAck(void) {
  uint8_t ack = 0;
  uint8_t waittime = 0;

  i2c_sclWrite(0);
  i2c_sdaWrite(1);
  i2c_softDelay();
  i2c_sclWrite(1);
  i2c_softDelay();

  while (i2c_sdaRead()) {
    waittime++;
    if (waittime > I2C_ACK_TIMEOUT_US) {
      i2c_Stop();
      ack = 1;
      break;
    }
    DWT_Delay_us(1);
  }

  i2c_sclWrite(0);
  i2c_softDelay();

  return ack;
}

/******************************************************************************************/
