#include "head.h"

char text[21],send[21];
uint8_t key_val,key_down,key_up,key_old,led_2=0,led_8=0,l_2,l_8;
uint8_t uart_flag,date[21],re_data,count,warn=0,lcd_page=0,xuan=0,zhuangtai=0,check=0;
double v_min=6.4,v_max=8.4,volt,vo_min,vo_max,min_old,max_old;
uint32_t time;


void lcd_show()
{
	volt=get_adc (&hadc2 );
//		sprintf (text,"    %d     ",xuan    );
//	LCD_DisplayStringLine (Line0,(uint8_t*)text);
	if(lcd_page ==0)
	{
	sprintf (text,"      BATTERY       ");
	LCD_DisplayStringLine (Line1 ,(uint8_t*)text);
		sprintf (text,"     VOLT:%.1lfV      ",volt    );
	LCD_DisplayStringLine (Line3 ,(uint8_t*)text);
		
		if(zhuangtai==0)
		{
			led_show (1,0);
		sprintf (text,"    STATE:IDLE      "    );
	   LCD_DisplayStringLine (Line4 ,(uint8_t*)text);
		}
		if(zhuangtai ==1)
		{
			led_show (1,1);
		sprintf (text,"    STATE:CHARGE    "    );
	   LCD_DisplayStringLine (Line4 ,(uint8_t*)text);	
			
		}
		l_2=1;

		if(volt>8.4)
		{
			l_8 =1;
		}
		else
		{
		l_8=0;
		}
	}
	
	
	if(lcd_page ==1)
	{

		led_show (8,0);
		led_show (2,0);
	sprintf (text,"        SET         "    );
	LCD_DisplayStringLine (Line1 ,(uint8_t*)text);
	sprintf (text,"      MIN:%.1lfV      ",v_min     );
	LCD_DisplayStringLine (Line3 ,(uint8_t*)text);		
	sprintf (text,"      MAX:%.1lfV      ",v_max    );
	LCD_DisplayStringLine (Line4 ,(uint8_t*)text);		
//		if(v_min<=volt &&volt<=v_max )

	

	l_2=0;


	}	
			
	
	
	
}

void  key1()
{
	if(l_8==1)
		{
			
	
		led_show (8,led_8);	
			
		}		



		if(l_2==1)
		{
	if(volt<v_min)
	{
		led_show (2,led_2 );
		}
	}
	

		warn=1;

		if(l_2==1)
		{
	if(volt>v_max)
	{

		led_show (2,led_2 );
		}
//		if(l_2==1&&l_8==1)
//		{
//					
//	
//		led_show (2,led_2 );
//			

//		led_show (8,led_8);	
//		}
	}	
	
if(v_min<=volt &&volt<=v_max )
{
	
	led_show (2,0);
	led_show (8,0);
	l_2=0;
	l_8=0;
}

	
	
}



void  led_show(uint8_t led,uint8_t mode)
{
	HAL_GPIO_WritePin (GPIOD,GPIO_PIN_2,GPIO_PIN_SET );
	if(mode)
	{
	HAL_GPIO_WritePin (GPIOC,GPIO_PIN_8<<(led-1),GPIO_PIN_RESET);	
	}
	else
	{
	HAL_GPIO_WritePin (GPIOC,GPIO_PIN_8<<(led-1),GPIO_PIN_SET);			
		
	}
	HAL_GPIO_WritePin (GPIOD,GPIO_PIN_2,GPIO_PIN_RESET );

}





uint8_t key_scan()
{
	uint8_t temp=0;
	if(HAL_GPIO_ReadPin (GPIOB,GPIO_PIN_0)==GPIO_PIN_RESET )    temp=1;
	if(HAL_GPIO_ReadPin (GPIOB,GPIO_PIN_1)==GPIO_PIN_RESET )    temp=2;
	if(HAL_GPIO_ReadPin (GPIOB,GPIO_PIN_2)==GPIO_PIN_RESET )    temp=3;
	if(HAL_GPIO_ReadPin (GPIOA,GPIO_PIN_0)==GPIO_PIN_RESET )    temp=4;	
	
	
	if(temp!=0)
	{
		HAL_Delay (50);
		temp=0;
	if(HAL_GPIO_ReadPin (GPIOB,GPIO_PIN_0)==GPIO_PIN_RESET )    temp=1;
	if(HAL_GPIO_ReadPin (GPIOB,GPIO_PIN_1)==GPIO_PIN_RESET )    temp=2;
	if(HAL_GPIO_ReadPin (GPIOB,GPIO_PIN_2)==GPIO_PIN_RESET )    temp=3;
	if(HAL_GPIO_ReadPin (GPIOA,GPIO_PIN_0)==GPIO_PIN_RESET )    temp=4;		
		
	}
	return temp;
	
}


void key_show()
{
	key_val =key_scan ();
	key_down =key_val &(key_val ^key_old );
	key_up =~key_val &(key_val ^key_old );	
	key_old =key_val ;
	
	
	if(key_down ==1)
	{
		lcd_page++;
		xuan=0;
		if(lcd_page >1)
		{
			lcd_page =0;
		}
		
	}
	
	if(lcd_page ==0)
	{
		if(key_down ==4)
		{
			
			zhuangtai=!zhuangtai;

		}
	}
	
	
	
	if(lcd_page ==1)
	{
		
	if(key_down ==2)
	{
		xuan++;
		if(xuan>1)
		{
			xuan=0;
		}
	}
	
	if(key_down ==3)
	{
		if(xuan==0)
		{
//			min_old=v_min;
	  if(((v_min+0.1)==v_max)||(v_min>v_max))
			{
				v_min=v_min -0.1;
//				vo_min =0;
			}

			
			if((v_min+0.2)<v_max)
			{
				v_min=v_min+0.1;
//			v_min=min_old +0.1;

			}

		}
		
		if(xuan==1)
		{
			v_max=v_max +0.1;
			if(v_max>8.4)
			{
				v_max=8.4;
			}
		}
	}
	
	
	
	if(key_down ==4)
	{
			if(xuan==0)
		{
			v_min=v_min -0.1;
			if(v_min <3.7)
			{
				v_min=3.7;
			}
		}
		
		if(xuan==1)
		{

			
			
		 if(((v_max-0.1)==v_min)||(v_max<v_min))
			{
				v_max=v_max+0.1;
				vo_max =0;
			}
			else  vo_max =1;
			
			if((v_max-0.2)>v_min&&vo_max ==1)
			{
				
				v_max=v_max -0.1;

			}
		}	
		
	}
	
	
	

	
}
	
	
	
	
	
	
	
}



double get_adc(ADC_HandleTypeDef *hadc)
{
	HAL_ADC_Start(hadc);
	uint32_t  val=HAL_ADC_GetValue(hadc);
	return (3.0*((3.3*val)/4095.0));
}





void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart)
{
	if(huart ->Instance ==USART1 )
	{
		uart_flag =1;
	
		date[count]=re_data;
		count++;
		TIM4->CNT=0;
		HAL_UART_Receive_IT(huart,&re_data ,1 );
		
		
	}
	
	
	
}



void  uart_show()
{
	if(uart_flag==1 )
	{
		if(TIM4->CNT>15)
		{
			if(date[0]=='C'&&date[1]=='h'&&date[2]=='e'&&date[3]=='c'&&date[4]=='k'&&date[5]=='_'&&date[6]=='V'&&date[7]=='O'&&date[8]=='L'&&date[9]=='T')
			{
				check=1;
				sprintf (send,"BATTERY:%.1lf",volt );
				HAL_UART_Transmit(&huart1 ,(uint8_t*)send ,sizeof (send),50);
				
			}    
	 
			
		 if(date[0]=='C'&&date[1]=='h'&&date[2]=='e'&&date[3]=='c'&&date[4]=='k'&&date[5]=='_'&&date[6]=='S'&&date[7]=='T'&&date[8]=='A'&&date[9]=='R'&&date[10]=='T')
			{
				check=2;
				if(zhuangtai==0)
				{
				sprintf (send,"START:IDLE" );
				HAL_UART_Transmit(&huart1 ,(uint8_t*)send ,sizeof (send),50);
				}
				if(zhuangtai ==1)
				{					
				sprintf (send,"START:CHARGE" );
				HAL_UART_Transmit(&huart1 ,(uint8_t*)send ,sizeof (send),50);
				}			
			}	
			else 
		 {
				sprintf (send,"error" );
				HAL_UART_Transmit(&huart1 ,(uint8_t*)send ,sizeof (send),50);
		 }

			
			
			
			
			uart_flag =0;
			for(int i=0;i<count;i++)
			{
				date[i]=0;
			}
			count=0;
			
			
		}
		
		
	}
	
	
	
	
}


void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim)
{
	if(htim->Instance ==TIM3)
	{
		
		time++;
		if(time%100==0)
		{
			
			led_2 =!led_2 ;
			led_8=!led_8;
			

			
		}
	}
	
	
	
}


































