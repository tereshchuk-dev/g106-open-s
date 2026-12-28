/* ADC1: PA3 (ch3) + internal channels (Vrefint 17, temp 16, VBAT 18).
 * Values are read on demand from radio_poll and shown on the SYSTEM > ADC screen. */
#include <stdint.h>
#include "stm32f4.h"
#include "adc.h"

#define ADC1_BASE 0x40012000u
#define ADC1_SR    REG32(ADC1_BASE + 0x00u)
#define ADC1_CR2   REG32(ADC1_BASE + 0x08u)
#define ADC1_SMPR1 REG32(ADC1_BASE + 0x0Cu)
#define ADC1_SMPR2 REG32(ADC1_BASE + 0x10u)
#define ADC1_SQR1  REG32(ADC1_BASE + 0x2Cu)
#define ADC1_SQR3  REG32(ADC1_BASE + 0x34u)
#define ADC1_DR    REG32(ADC1_BASE + 0x4Cu)
#define ADC_CCR    REG32(0x40012304u)

void adc_init(void)
{
    RCC->APB2ENR |= RCC_APB2ENR_ADC1;
    /* ADCPRE = 01 (PCLK2/4, bits 16..17), TSVREFE (bit 23), VBATE (bit 24) */
    ADC_CCR = (ADC_CCR & ~(3u << 16)) | (1u << 16) | (1u << 23) | (1u << 24);

    REG32(ADC1_BASE + 0x04u) = 0;           /* CR1 = 0 */
    ADC1_SMPR1 = 0x07FFFFFFu;               /* 480 cycles, all channels */
    ADC1_SMPR2 = 0x07FFFFFFu;
    ADC1_SQR1 = 0;

    /* PA3 analog, no pull */
    GPIOA->MODER = (GPIOA->MODER & ~(3u << 6)) | (3u << 6);
    GPIOA->PUPDR &= ~(3u << 6);

    /* EXTSEL = 1111 (SWSTART, bits 24..27), EXTEN = 01 (bits 28..29), ADON = 1 */
    ADC1_CR2 = (ADC1_CR2 & ~((0xFu << 24) | (3u << 28))) | (0xFu << 24) | (1u << 28) | 1u;

    for (volatile int i = 0; i < 10000; i++)
        ;
}

uint16_t adc_read(int ch)
{
    ADC1_SQR3 = (uint32_t)ch;
    ADC1_SR &= ~2u;                         /* clear EOC */
    ADC1_CR2 |= (1u << 30);                 /* SWSTART */
    for (uint32_t i = 0; i < 100000u; i++)
        if (ADC1_SR & 2u)
            return (uint16_t)ADC1_DR;
    return 0xFFFFu;
}
