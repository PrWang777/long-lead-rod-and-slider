#include "stm32f10x.h"                  // Device header
#include "Delay.h"
#include "OLED.h"
#include "Key.h"
uint8_t KeyNum;


/*一个脉冲波 通过pa1口控制转动*/		


void enable(void){
GPIO_ResetBits(GPIOA, GPIO_Pin_2);
}

void disenable(void){
GPIO_SetBits(GPIOA, GPIO_Pin_2);
}
void done(void){
GPIO_ResetBits(GPIOA, GPIO_Pin_1);
Delay_ms(1);	
GPIO_SetBits(GPIOA, GPIO_Pin_1);
Delay_ms(1);	
}
		
void right(void){
GPIO_ResetBits(GPIOA, GPIO_Pin_0);
OLED_ShowString(1, 1, "slider");	
OLED_ShowString(2, 1, "state:right");
	
	

}

/*顺时针转动，当pa0口为0的时候是顺时针*/
void left(void){
GPIO_SetBits(GPIOA, GPIO_Pin_0);
	OLED_ShowString(1, 1, "slider");	//1行3列显示字符串HelloWorld!
	OLED_ShowString(2, 1, "state: left");

}
/*逆转动，当pa0口为1的时候是逆时针*/



int main(void)
{
	
	
/*开启时钟*/
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA, ENABLE);	//开启GPIOA的时钟
															//使用各个外设前必须开启时钟，否则对外设的操作无效
	
	/*GPIO初始化*/
	GPIO_InitTypeDef GPIO_InitStructure;					//定义结构体变量
	
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;		//GPIO模式，赋值为推挽输出模式
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_All;				//GPIO引脚，赋值为所有引脚
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;		//GPIO速度，赋值为50MHz
	
	GPIO_Init(GPIOA, &GPIO_InitStructure);					//将赋值后的构体变量传递给GPIO_Init函数
															//函数内部会自动根据结构体的参数配置相应寄存器
						
	
	/*模块初始化*/
	OLED_Init();	
    Key_Init();
	
	/*OLED显示*/


	
	//C语言无法直接写出二进制数字，故需要用十六进制表示

		
		
		
	while (1)
	{
	enable();	
	left();
	for(int i=0;i<=2000;i++){
	done();
	}	
    disenable();
	Delay_ms(1000);	
	enable();
	right();
	for(int i=0;i<=2000;i++){
	done();
	}		
	disenable();
	Delay_ms(1000);	
	}
}
