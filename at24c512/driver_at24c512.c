#include "driver_at24c512.h"
#include "driver_delay.h"
#include "driver_lcd.h"
#include "st7789.h"
#include "usart.h"
#include <stdio.h>

// SLAVE ADDRESS+W为0xA0，SLAVE ADDRESS+R为0xA1
#define AT24C512_ADDRESS_WRITE               0xA0
#define AT24C512_ADDRESS_READ                0xA1
#define Delay_Time                           20

static void SDA(uint8_t x){

    HAL_GPIO_WritePin(AT24C512_SDA_GPIO_Port, AT24C512_SDA_Pin, (GPIO_PinState)x);
    Delay_us(Delay_Time);
    
}

static void SCL(uint8_t x){

    HAL_GPIO_WritePin(AT24C512_SCL_GPIO_Port, AT24C512_SCL_Pin, (GPIO_PinState)x);
    Delay_us(Delay_Time);
    
}

uint8_t SDA_GET(void){

    uint8_t BitValue;
    BitValue = HAL_GPIO_ReadPin(AT24C512_SDA_GPIO_Port, AT24C512_SDA_Pin);
    Delay_us(Delay_Time);
    return BitValue;
}


/**************************************************************************************/

void IIC_Start(void)
{
	SDA(1);
	SCL(1);
	SDA(0);
	SCL(0);
}

void IIC_Stop(void)
{
	SDA(0);
	SCL(1);	
	SDA(1);
}

void IIC_Send_Ack(unsigned char ack)
{
	SDA(ack);
	SCL(1);
	SCL(0);
}

unsigned char I2C_WaitAck(void)
{
	uint8_t Ackbit;
	SDA(1);
	SCL(1);
	Ackbit = SDA_GET();
	SCL(0);
	return Ackbit;
}

void Send_Byte(uint8_t dat)
{
	uint8_t i;
	for( i = 0; i < 8; i++){
		SDA(dat & (0x80 >> i));
		SCL(1);
		SCL(0);	
	}
}

unsigned char Read_Byte(void)
{
	uint8_t i, Byte = 0x00;
	SDA(1);
	for( i = 0; i < 8; i++){
		SCL(1);
		if (SDA_GET() == 1) {Byte |= (0x80 >> i);}
		SCL(0);
	}
	return Byte;
}

/**************************************************************************************/

void AT24C512_WriteByte(uint16_t WordAddress,unsigned char Data)
{
        IIC_Start();
        Send_Byte(AT24C512_ADDRESS_WRITE);
        I2C_WaitAck();
        Send_Byte((WordAddress >> 8) & 0xFF);
        I2C_WaitAck();
        Send_Byte(WordAddress & 0xFF);
        I2C_WaitAck();
        Send_Byte(Data);
        I2C_WaitAck();
        IIC_Stop();
}

unsigned char AT24C512_ReadByte(uint16_t WordAddress)
{
        unsigned char Data;
        IIC_Start();
        Send_Byte(AT24C512_ADDRESS_WRITE);
        I2C_WaitAck();
        Send_Byte((WordAddress >> 8) & 0xFF);
        I2C_WaitAck();
        Send_Byte(WordAddress & 0xFF);
        I2C_WaitAck();
        IIC_Start();
        Send_Byte(AT24C512_ADDRESS_READ);
        I2C_WaitAck();
        Data=Read_Byte();
        IIC_Send_Ack(1);
        IIC_Stop();
        return Data;
}

void AT24C512_WriteBytes(uint16_t WordAddress,unsigned char *Data,uint16_t Length)
{
        uint16_t i;
        IIC_Start();
        Send_Byte(AT24C512_ADDRESS_WRITE);
        I2C_WaitAck();
        Send_Byte((WordAddress >> 8) & 0xFF);
        I2C_WaitAck();
        Send_Byte(WordAddress & 0xFF);
        I2C_WaitAck();
        for(i = 0; i < Length; i++){
                Send_Byte(Data[i]);
                I2C_WaitAck();
        }
        IIC_Stop();
        
        HAL_Delay(10);
}

void AT24C512_ReadBytes(uint16_t WordAddress,unsigned char *Data,uint16_t Length)
{
        uint16_t i;
        IIC_Start();
        Send_Byte(AT24C512_ADDRESS_WRITE);
        I2C_WaitAck();
        Send_Byte((WordAddress >> 8) & 0xFF);
        I2C_WaitAck();
        Send_Byte(WordAddress & 0xFF);
        I2C_WaitAck();
        IIC_Start();
        Send_Byte(AT24C512_ADDRESS_READ);
        I2C_WaitAck();
        for(i = 0; i < Length; i++){
                Data[i] = Read_Byte();
                if(i < Length - 1){
                        IIC_Send_Ack(0);
                }else{
                        IIC_Send_Ack(1);
                }
        }
        IIC_Stop();
        
        HAL_Delay(10);

}
void AT24C512_printf(uint16_t WordAddress, uint16_t Length){

	uint8_t ReadData;
	
	for(uint8_t i = 0; i < Length; i ++){
	
		ReadData = AT24C512_ReadByte(WordAddress);
		WordAddress++;
		HAL_Delay(10);
		printf("0x%02X \r\n", ReadData);
	}
	
}
	

uint16_t AT24C512_START(void){

	uint8_t Open_Count[3] = {0};
	uint16_t OpenPower_Count = 0;
	
	AT24C512_ReadBytes(0, Open_Count, 3);
	
//	Open_Count[0] = AT24C512_ReadByte(0);
	HAL_Delay(10);
	
	if(Open_Count[0] != First_Flag){          //表示第一次上电
	
		Open_Count[0] = First_Flag;
		Open_Count[1] = 1;
		Open_Count[2] = 0;
		
		
	}else{                                    //不是第一次上电
	
		Open_Count[1] ++;
		if(Open_Count[1] >= Count_Max){
		
			Open_Count[1] = 0;
			Open_Count[2] ++;
			
		}
		
	}
	
	AT24C512_WriteBytes(0, Open_Count, 3);
	
	return OpenPower_Count = Open_Count[1] + Open_Count[2] * Count_Max;
	
}


void AT24C512_Test(void){
    unsigned char dat1 = 0;
    unsigned char dat2 = 0;

    printf("AT24C512 Test Start\r\n");

    AT24C512_WriteByte(5,48);
    HAL_Delay(10);

    AT24C512_WriteByte(8,66);
    HAL_Delay(10);

    dat1 = AT24C512_ReadByte(5);
    HAL_Delay(10);
    dat2 = AT24C512_ReadByte(8);
    HAL_Delay(10);

    printf("dat1 = %d\r\n",dat1);
    printf("dat2 = %d\r\n",dat2);
}

//单片机上电次数
void AT24C512_POWER(void){

	uint16_t count_power = AT24C512_START();
	
//	LCD_ShowIntNum(320 - 16 * 3, 150, count_power, 4, WHITE, BLACK, 16);
	st7789_draw_uint(200, 300, count_power, ST7789_COLOR_MAGENTA, ST7789_COLOR_BLACK, 2);
	
}
