# STM32 ADC Sampling & Conversion

# Project Setup 

## ADC Background

## ADC Register Configuration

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

# Code

```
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
```
Switching to debugger mode and using the live expression allows us to see ADC_Value in real time. Rotating the potentiometer shows that the values range for 4095 to 0. 