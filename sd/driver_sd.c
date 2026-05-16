#if 0

#include "driver_sd.h"
#include "sdio.h"
#include "usart.h"


uint8_t ReadBuf_3200[3200];
uint8_t ReadBuf_108800[108800];


uint8_t writeBuf[BLOCK_SIZE];
uint8_t readBuf[BLOCK_SIZE];
 
uint8_t buffer_TX[NUMBERS_PER_CHUNK];  // 用于暂时存储需要发送到SD卡的数据
uint8_t buffer_RX[NUMBERS_PER_CHUNK];  // 用于接收从SD卡中读取来的数据	 


void SD_Card_Info(void){

    HAL_SD_CardInfoTypeDef cardInfo;
    
    if(HAL_SD_GetCardInfo(&hsd, &cardInfo) == HAL_OK){
    
        printf("CardType = %d \r\n", cardInfo.CardType);
        printf("CardVersion = %d \r\n", cardInfo.CardVersion);
        printf("Class = %d \r\n", cardInfo.Class);
        printf("RelCardAdd = %d \r\n", cardInfo.RelCardAdd);
        printf("BlockNbr = %d \r\n", cardInfo.BlockNbr);
        printf("BlockSize = %d \r\n", cardInfo.BlockSize);
        printf("LogBlockNbr = %d \r\n", cardInfo.LogBlockNbr);
        printf("LogBlockSize = %d \r\n", cardInfo.LogBlockSize);
        
    }else{
    
        printf("获取卡信息失败\r\n");
    }
}

void SD_Write_Read_Test(void){

    int i = 0;
    
    for(i = 0; i < 512; i++){
    
        writeBuf[i] = i & 0xFF;
        
    }
    
    if(HAL_SD_WriteBlocks(&hsd, writeBuf, 0, 1, HAL_MAX_DELAY) == HAL_OK){
    
        printf("数据写入成功");
        
    }else{
        
        printf("数据写入失败");
        return;
        
    }
    
    HAL_Delay(1000);
    
    memset(readBuf, 0, sizeof(readBuf));
    
    if(HAL_SD_ReadBlocks(&hsd, readBuf, 0, 1, HAL_MAX_DELAY) == HAL_OK){
    
        for(i = 0; i < 512; i++){
        
            printf("0x%02X ", readBuf[i]);
            
        }
        
        printf("\r\n");
    }else{
    
        printf("读取失败\r\n");
        
    }
}

/*********************************************************************************/
/*巨量数据写入SD卡*/
uint16_t BlockofSize(uint32_t bufSize){

    uint16_t BlockNum = 0;
    BlockNum = bufSize / BLOCKSIZE + 1;
    
    return BlockNum;
    
    
//    uint16_t BlockNum = 0;
//    BlockNum = BufSize / BLOCK_SIZE + 1;
    
//    printf("BlockNum = %d\r\n", BlockNum);
//    printf("BlockNum = %X\r\n", param[0]);
//    printf("BlockNum = %X\r\n", param[1]);
//    printf("BlockNum = %X\r\n", param[2]);
//    printf("BlockNum = %X\r\n", param[3]);
//    printf("BlockNum = %X\r\n", param[30]);
//    printf("BlockNum = %X\r\n", param[47]);
//    printf("BlockNum = %X\r\n", param[3199 - 16]);
    
    
//    HAL_SD_WriteBlocks(&hsd, (uint8_t *)gImage_QQ, 0, 1, HAL_MAX_DELAY);

}

/******************************************************************************
      函数说明：显示图片
      入口数据：x,y起点坐标
                length 图片长度
                width  图片宽度
                SD块   起始地址    
      返回值：  无
******************************************************************************/
void LCD_ShowPicture_SD_40_40(u16 x,u16 y,u8 AddrSD)
{
    
    HAL_SD_ReadBlocks(&hsd, ReadBuf_3200, AddrSD, BlockofSize(3200), HAL_MAX_DELAY);
    
	u16 i,j;
	u32 k=0;
	LCD_Address_Set(x,y,x+40-1,y+40-1);
	for(i=0;i<40;i++)
	{
		for(j=0;j<40;j++)
		{
			LCD_WR_DATA8(ReadBuf_3200[k*2]);
			LCD_WR_DATA8(ReadBuf_3200[k*2+1]);
			k++;
		}
	}			
}

void LCD_ShowPicture_SD_170_320(u8 AddrSD)
{
      
    HAL_SD_ReadBlocks(&hsd, ReadBuf_108800, AddrSD, BlockofSize(108800), HAL_MAX_DELAY);
    
	u16 i,j;
	u32 k=0;
	LCD_Address_Set(0, 0 , 0 + 170 - 1, 0 + 320 - 1);
	for(i=0;i<170;i++)
	{
		for(j=0;j<320;j++)
		{
			LCD_WR_DATA8(ReadBuf_108800[k*2]);
			LCD_WR_DATA8(ReadBuf_108800[k*2+1]);
			k++;
		}
	}
}

void SD_Read_Block(uint32_t BlockAdd){

    int i = 0;
    
    memset(readBuf, 0, sizeof(readBuf));
    
    if(HAL_SD_ReadBlocks(&hsd, readBuf, BlockAdd, 1, HAL_MAX_DELAY) == HAL_OK){
    
        for(i = 0; i < 512; i++){
        
            printf("0x%02X ", readBuf[i]);
            
        }
        
        printf("\r\n");
    }else{
    
        printf("读取失败\r\n");
        
    }
    
}

/*SD卡巨量数据读出SD卡*/
//BlockAdd     数据起始地址
//BlockSize    数据读取块数
void SD_Read_Block_Large(uint16_t BlockAdd, uint16_t BlockSize){
    
    uint16_t D;
    D = BlockAdd + BlockSize;
    for(; BlockAdd < D; BlockAdd++){
    
        printf("这块扇区是第%d块扇区\r\n", BlockAdd);
        SD_Read_Block(BlockAdd);
        printf("\r\n");
        
    }
    
}







#endif

