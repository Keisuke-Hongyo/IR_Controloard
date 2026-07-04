#include "ch32v003fun.h"
#include <stdio.h>
#include <stdlib.h>
#include "irrecv.h"

#define SER		PC1			// シリアルデータ
#define SRCLK	PC2			// クロック
#define RCLK	PC4			// ラッチ

void serialOutputData(unsigned char );

// 初期化関数初期化関数
void init()
{
	// Enable GPIOA,TIM2
	RCC->APB2PCENR |= (RCC_APB2Periph_AFIO | RCC_APB2Periph_GPIOA | RCC_APB2Periph_GPIOC );
	RCC->APB1PCENR |= (RCC_APB1Periph_TIM2);

	// 赤外線入力ピン
	funPinMode(IR_INPUT_PIN, FUN_INPUT);
	
	// 74HC595制御ピン
	funPinMode(SER, FUN_OUTPUT);
	funPinMode(SRCLK, FUN_OUTPUT);
	funPinMode(RCLK, FUN_OUTPUT);

	funDigitalWrite(SER, FUN_HIGH);
	funDigitalWrite(SRCLK, FUN_HIGH);
	funDigitalWrite(RCLK, FUN_HIGH);

	//TIM2 フリーカウンタ
    TIM2->PSC = 48 - 1;			//TIM2プリスケーラ　 1count/us
    TIM2->CTLR1 |= TIM_CEN;		//TIM2カウント有効(CEN)
}

// 
void serialOutputData(unsigned char data)
{
	unsigned char i;
	// LATCH OFF
	funDigitalWrite(RCLK, FUN_LOW);
	
	// Write Data 
	for(i=0;i<8;i++){
		if((data >> i) & 0x01){				// LSB First
		//if((data << i) & 0x80){					// MSB First
			funDigitalWrite(SER, FUN_HIGH);
		} else {
			funDigitalWrite(SER, FUN_LOW);
		}
		// Clock HIGH
		funDigitalWrite(SRCLK, FUN_HIGH);
		// Clock LOW
		funDigitalWrite(SRCLK, FUN_LOW);
	}
	// LATCH ON
	funDigitalWrite(RCLK, FUN_HIGH);
}
// main Program 
int main(void) { 
	unsigned char dat;

	RcvCode pat;
	NEC_IR_DATA irdata;

	// システム初期化 -> 必ずいる！
	SystemInit();

	printf("systemclock=%d \n",FUNCONF_SYSTEM_CORE_CLOCK);

  	// SysTick初期設定(1ms割込設定)
	init();

	printf("IR RECIVER TEST\n");
	
	serialOutputData(0x00);
	
	dat = 0x00;

	while (1) {
		// 赤外線リモコンのデータを読み込み
		// NECフォーマット
		pat = NecIrChek(&irdata);
		if(pat == recv_ok) {
			printf("RCV OK!\n");
			printf("Recive Data: Customer Code = 0x%02x Data = 0x%02x \n"
							,irdata.customercode,irdata.data);
			//serialOutputData(irdata.data);
			dat = ~dat;
			serialOutputData(dat);
		} 
	}
}