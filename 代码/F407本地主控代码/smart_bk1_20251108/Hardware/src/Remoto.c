#include "Remoto.h"

uint8_t InfraredRecvData[4]; //存放红外线解码接收的数据
uint8_t InfraredRecvState=0; //0表示未接收到数据,1表示接收到数据 

/*
函数功能: 测量高电平持续的时间
*/
uint32_t Infrared_GetTime_H(void)
{
    TIM6->CNT=0;
    TIM6->CR1|=1<<0;    //开启定时器
    while(NEC_IR){}     //等待高电平结束
    TIM6->CR1&=~(1<<0); //关闭定时器
    return TIM6->CNT;
}
 
/*
函数功能: 测量低电平持续的时间
*/
uint32_t Infrared_GetTime_L(void)
{
    TIM6->CNT=0;
    TIM6->CR1|=1<<0;    //开启定时器
    while(!NEC_IR){}     //等待低电平结束
    TIM6->CR1&=~(1<<0); //关闭定时器
    return TIM6->CNT;
}
 
 
/*
函数功能:  外部中断线9_5服务函数
*/
void HAL_GPIO_EXTI_Callback(uint16_t GPIO_Pin)
{
	if(GPIO_Pin == RemotoOUT_Pin)
	{
		uint32_t time;
		uint8_t i,j,data=0;
	  
		//清除中断线9上的中断请求
		EXTI->PR|=1<<9;
	  
		time=Infrared_GetTime_L();       //得到低电平时间
		if(time<7000||time>10000)return; //标准时间: 9000us
		time=Infrared_GetTime_H();       //得到高电平时间
		if(time<3000||time>5500)return;  //标准时间4500us
		
		//正式解码NEC协议
		for(i=0;i<4;i++)
		{
			for(j=0;j<8;j++)
			{
				 time=Infrared_GetTime_L();       //得到低电平时间
				 if(time<400||time>700)return;    //标准时间: 560us
				 
				 time=Infrared_GetTime_H();       //得到高电平时间
				 if(time>1400&&time<1800)         //数据1 1680us
				 {
					data>>=1;
					data|=0x80;
				 }
				 else if(time>400&&time<700)   //数据0 560us
				 {
					data>>=1;
				 }
				 else return;
			}
			InfraredRecvData[i]=data; //存放解码成功的值
		  }
		
		  //解码成功
		  InfraredRecvState=1;
	}
}

