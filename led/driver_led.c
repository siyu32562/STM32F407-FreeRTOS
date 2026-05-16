#include "driver_led.h"


//开发板自己带的指示灯    PB2 
void LED_ON(void){

	HAL_GPIO_WritePin(BSP_LED_GPIO_Port, BSP_LED_Pin, GPIO_PIN_SET);
}

void LED_OFF(void){

	HAL_GPIO_WritePin(BSP_LED_GPIO_Port, BSP_LED_Pin, GPIO_PIN_RESET);	
}

void LED_TURN(void){

	HAL_GPIO_TogglePin(BSP_LED_GPIO_Port, BSP_LED_Pin);
}


void Color_Green_ON(void){

	HAL_TIM_PWM_Start(&htim4, TIM_CHANNEL_1);
	
	__HAL_TIM_SetCompare(&htim4, TIM_CHANNEL_1, 0);
	
}

void Color_Green_OFF(void){

	HAL_TIM_PWM_Stop(&htim4, TIM_CHANNEL_1);
	
}

void Color_Green_PWM(void){

	uint8_t i;
	
	for(i = 0; i < 100; i ++){
	
		__HAL_TIM_SetCompare(&htim4, TIM_CHANNEL_1, i);
		HAL_Delay(10);
		
	}
	
	for(i = 0; i < 100; i ++){
	
		__HAL_TIM_SetCompare(&htim4, TIM_CHANNEL_1, 100 - i);
		HAL_Delay(10);
		
	}

}

void Color_Red_ON(void){

	HAL_TIM_PWM_Start(&htim4, TIM_CHANNEL_2);
	
	__HAL_TIM_SetCompare(&htim4, TIM_CHANNEL_2, 0);
	
}

void Color_Red_OFF(void){

	HAL_TIM_PWM_Stop(&htim4, TIM_CHANNEL_2);
	
}

void Color_Red_PWM(void){

	uint8_t i;
	
	for(i = 0; i < 100; i ++){
	
		__HAL_TIM_SetCompare(&htim4, TIM_CHANNEL_2, i);
		HAL_Delay(10);
		
	}
	
	for(i = 0; i < 100; i ++){
	
		__HAL_TIM_SetCompare(&htim4, TIM_CHANNEL_2, 100 - i);
		HAL_Delay(10);
		
	}
	
}

void Color_Blue_ON(void){

	HAL_TIM_PWM_Start(&htim4, TIM_CHANNEL_3);
	
	__HAL_TIM_SetCompare(&htim4, TIM_CHANNEL_3, 0);
	
}

void Color_Blue_OFF(void){

	HAL_TIM_PWM_Stop(&htim4, TIM_CHANNEL_3);
	
}

void Color_Blue_PWM(void){

	uint8_t i;
	
	for(i = 0; i < 100; i ++){
	
		__HAL_TIM_SetCompare(&htim4, TIM_CHANNEL_3, i);
		HAL_Delay(10);
		
	}
	
	for(i = 0; i < 100; i ++){
	
		__HAL_TIM_SetCompare(&htim4, TIM_CHANNEL_3, 100 - i);
		HAL_Delay(10);
		
	}
	
}

void Color_ON(uint8_t Color){

	if(Color == 0x5A){
	
		Color_Green_ON();
		
	}
	
	if(Color == 0x5B){
	
		Color_Red_ON();
		
	}
	
	if(Color == 0x5C){
	
		Color_Blue_ON();
		
	}
	
}

void Color_OFF(uint8_t Color){

	if(Color == 0x5A){
	
		Color_Green_OFF();
		
	}
	
	if(Color == 0x5B){
	
		Color_Red_OFF();
		
	}
	
	if(Color == 0x5C){
	
		Color_Blue_OFF();
		
	}
	
}













void LED_Tick(void)
{
	static uint8_t Count, i;
	
	Count ++;
	
	if (Count >= 10)
	{
		Count = 0;
		
		i = (i + 1) % 200;
		if(i <= 100){
		
			__HAL_TIM_SetCompare(&htim4, TIM_CHANNEL_2, i);
			
		}else{
		
			__HAL_TIM_SetCompare(&htim4, TIM_CHANNEL_2, 200 - i);
			
		}
		
		
	}
}



