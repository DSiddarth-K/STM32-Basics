#include <stdint.h>
#include "stm32f446xx.h"

volatile uint16_t ADC_Value = 0;


#if !defined(__SOFT_FP__) && defined(__ARM_FP)
  #warning "FPU is not initialized, but the project is compiling for an FPU. Please initialize the FPU before use."
#endif

void init(void){
		RCC->AHB1ENR |= RCC_AHB1ENR_GPIOAEN;
		RCC->APB2ENR |= RCC_APB2ENR_ADC1EN;
		/*A I/O*/
		GPIOA->MODER &= ~(3U << (1 * 2));
		GPIOA->MODER |= (3U << (1 * 2));

		/*ADC Config*/
		ADC1->CR1 &= ~(3U << (12 * 2));
		ADC1->SMPR2 &= ~(7U << 3 );
		ADC1->SMPR2 |= (0U << 3 );
		ADC1->SQR1 &= ~(15U << (10 * 2));
		ADC1->SQR3 &= ~(31U << 0);
		ADC1->SQR3 |= (1U << 0);
		ADC1->CR2 |= (1 << 1);
		/* ADC Enable */
		ADC1->CR2 |= (1U << 0);
}


int main(void)
{
	init();
	ADC1->CR2 |= (1U << 30);
	while(1){
		if(ADC1->SR & (1U << 1)){
			ADC_Value = ADC1->DR;
		}
	}
}
