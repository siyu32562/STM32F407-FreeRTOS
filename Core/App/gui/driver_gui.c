#include "./gui/driver_gui.h"


uint8_t LED_Flag;
uint8_t GREEN_Data, RED_Data, BLUE_Data;


void LCD_GUI_SHOW(void){

	LCD_DrawRectangle(LCD_Showx, LCD_Width * 0, LCD_Showy, LCD_Width * 1, GREEN);
	LCD_ShowIntNum(0, LCD_Width * 0 + 8, GREEN_Data, 4, GREEN, BLACK, 16);
	LCD_DrawRectangle(LCD_Showx, LCD_Width * 2, LCD_Showy, LCD_Width * 3, RED);
	LCD_ShowIntNum(0, LCD_Width * 2 + 8, RED_Data, 4, RED, BLACK, 16);
	LCD_DrawRectangle(LCD_Showx, LCD_Width * 4, LCD_Showy, LCD_Width * 5, BLUE);
	LCD_ShowIntNum(0, LCD_Width * 4 + 8, BLUE_Data, 4, BLUE, BLACK, 16);
	
}

void LCD_GUI_Updata(void){

	if(LED_Flag == 0){
	
		if(KEYNUM == 1){
						
			GREEN_Data += 10;
			if(GREEN_Data >= 200){
			
				GREEN_Data = 200;
				
			}
			__HAL_TIM_SetCompare(&htim4, TIM_CHANNEL_1, GREEN_Data);
			LCD_Fill(LCD_Showx, LCD_Width * 0, LCD_Showx + GREEN_Data, LCD_Width * 1, GREEN);
			
		}

		if(KEYNUM == 2){
		
			LCD_Fill(LCD_Showx + 1, LCD_Width * 0 + 1, LCD_Showy, LCD_Width * 1, BLACK);
			GREEN_Data -= 10;
			if(GREEN_Data >= 200){
			
				GREEN_Data = 0;
				
			}

			__HAL_TIM_SetCompare(&htim4, TIM_CHANNEL_1, GREEN_Data);
			LCD_Fill(LCD_Showx + 1, LCD_Width * 0 + 1, LCD_Showx + GREEN_Data, LCD_Width * 1, GREEN);
			
		}
				
		
		LCD_ShowIntNum(0, LCD_Width * 0 + 8, GREEN_Data, 4, GREEN, BLACK, 16);
		
	}
	
	if(LED_Flag == 1){
	
		if(KEYNUM == 1){
						
			RED_Data += 10;
			if(RED_Data >= 200){
			
				RED_Data = 200;
				
			}
			__HAL_TIM_SetCompare(&htim4, TIM_CHANNEL_2, RED_Data);
			LCD_Fill(LCD_Showx, LCD_Width * 2, LCD_Showx + RED_Data, LCD_Width * 3, RED);
			
		}

		if(KEYNUM == 2){
		
			LCD_Fill(LCD_Showx + 1, LCD_Width * 2 + 1, LCD_Showy, LCD_Width * 3, BLACK);
			RED_Data -= 10;
			if(RED_Data >= 200){
			
				RED_Data = 0;
				
			}

			__HAL_TIM_SetCompare(&htim4, TIM_CHANNEL_2, RED_Data);
			LCD_Fill(LCD_Showx + 1, LCD_Width * 2 + 1, LCD_Showx + RED_Data, LCD_Width * 3, RED);
			
		}
		
		
		
		LCD_ShowIntNum(0, LCD_Width * 2 + 8, RED_Data, 4, RED, BLACK, 16);
		
	}
	
	if(LED_Flag == 2){
	
		if(KEYNUM == 1){
						
			BLUE_Data += 10;
			if(BLUE_Data >= 200){
			
				BLUE_Data = 200;
				
			}
			__HAL_TIM_SetCompare(&htim4, TIM_CHANNEL_3, BLUE_Data);
			LCD_Fill(LCD_Showx, LCD_Width * 4, LCD_Showx + BLUE_Data, LCD_Width * 5, BLUE);
			
		}

		if(KEYNUM == 2){
		
			LCD_Fill(LCD_Showx + 1, LCD_Width * 4 + 1, LCD_Showy, LCD_Width * 5, BLACK);
			BLUE_Data -= 10;
			if(BLUE_Data >= 200){
			
				BLUE_Data = 0;
				
			}

			__HAL_TIM_SetCompare(&htim4, TIM_CHANNEL_3, BLUE_Data);
			LCD_Fill(LCD_Showx + 1, LCD_Width * 4 + 1, LCD_Showx + BLUE_Data, LCD_Width * 5, BLUE);
			
		}
		
		
		
		LCD_ShowIntNum(0, LCD_Width * 4 + 8, BLUE_Data, 4, BLUE, BLACK, 16);
		
	}
	
	
	
	
	
	
	
	if(KEYNUM == 3){

		LED_TURN();
		LED_Flag += 1 ;
		if(LED_Flag >= 3) LED_Flag = 0;

	}	
	
	LCD_ShowIntNum(LCD_Showy + 4, LCD_Width * 0 + 8, LED_Flag, 4, GREEN, BLACK, 16);

	
	
	
}












