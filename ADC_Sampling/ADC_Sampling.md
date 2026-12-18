# STM32 ADC Sampling & Conversion

# Project Setup 

A petentiometer is connected to the +3v3 and GND pins with the midpoint connected to pin A1. This pin is setup as an analog input pin and used to read the input signal.

## ADC Background

The STM32-F446x is equipped with 3 12-bit 2.4 MSPS ADCs that can be run in triple interleaved mode for up to 7.2 MSPS. The ADC uses successive approximation to convert an analog voltage to digital values.

# Successive Approximation 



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