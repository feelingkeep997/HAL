#ifndef __IIC_H
#define __IIC_H

#include "stm32f1xx_hal.h"

// ==================== 引脚配置（用户自行填写） ====================

/*
 * IIC总线引脚定义
 * SCL: 时钟线，由主机控制，用于同步数据传输
 * SDA: 数据线，双向，用于传输数据和地址信息
 *
 * 硬件连接说明：
 *   PB10 -> MPU6050 SCL
 *   PB11 -> MPU6050 SDA
 *
 * 注意：IIC总线需要外部上拉电阻（通常4.7KΩ）连接到VCC
 */
#define IIC_SCL_PORT    GPIOB           // SCL引脚端口：GPIOB
#define IIC_SCL_PIN     GPIO_PIN_10     // SCL引脚号：PB10
#define IIC_SDA_PORT    GPIOB           // SDA引脚端口：GPIOB
#define IIC_SDA_PIN     GPIO_PIN_11     // SDA引脚号：PB11

// ==================== GPIO控制宏 ====================

/*
 * IIC_SCL(x) - 控制SCL时钟线电平
 * 参数x: 1=高电平, 0=低电平
 * 原理：使用HAL库函数设置GPIO引脚状态
 */
#define IIC_SCL(x)      HAL_GPIO_WritePin(IIC_SCL_PORT, IIC_SCL_PIN, (x) ? GPIO_PIN_SET : GPIO_PIN_RESET)

/*
 * IIC_SDA(x) - 控制SDA数据线电平
 * 参数x: 1=高电平, 0=低电平
 * 原理：使用HAL库函数设置GPIO引脚状态
 */
#define IIC_SDA(x)      HAL_GPIO_WritePin(IIC_SDA_PORT, IIC_SDA_PIN, (x) ? GPIO_PIN_SET : GPIO_PIN_RESET)

/*
 * IIC_SDA_READ() - 读取SDA数据线当前电平状态
 * 返回值: 1=高电平, 0=低电平
 * 用途：在读取数据和检测应答信号时使用
 */
#define IIC_SDA_READ()  HAL_GPIO_ReadPin(IIC_SDA_PORT, IIC_SDA_PIN)

// ==================== 函数声明 ====================

/*
 * IIC总线基础操作函数
 * 这些函数实现了IIC协议的基本时序
 */

void IIC_Init(void);                    // IIC总线初始化，配置GPIO引脚
void IIC_Start(void);                   // 发送起始信号（SCL高电平时SDA产生下降沿）
void IIC_Stop(void);                    // 发送停止信号（SCL高电平时SDA产生上升沿）
void IIC_SendByte(uint8_t byte);        // 发送一个字节数据（先发高位MSB）
uint8_t IIC_ReadByte(void);             // 读取一个字节数据（先读高位MSB）
uint8_t IIC_WaitAck(void);              // 等待从机应答信号（返回0=应答，1=无应答）
void IIC_Ack(void);                     // 主机发送应答信号（SDA拉低，表示继续接收）
void IIC_NAck(void);                    // 主机发送非应答信号（SDA拉高，表示停止接收）

#endif
