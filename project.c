
#include <LPC17xx.h>
#include <stdio.h>
#include "LCD.h"

#define ADC_CHANNEL_2   (1U << 2)  /* ADC0.2: P0.25 */
#define BUZZER_PIN      (1U << 0)  /* P2.0 */
#define TEMP_THRESHOLD  400U       /* 40.0 degrees C */

unsigned int adc_value;
unsigned int temperature_x10;
unsigned int whole;
unsigned int decimal;

char line[17];

/* Read the LM35 temperature sensor through ADC0.2 */
unsigned int read_adc(void)
{
    /* Clear START bits */
    LPC_ADC->ADCR &= ~(7U << 24);

    /* Start ADC conversion */
    LPC_ADC->ADCR |= (1U << 24);

    /* Wait until conversion completes */
    while ((LPC_ADC->ADDR2 & (1U << 31)) == 0)
    {
        /* Wait */
    }

    /* Return 12-bit ADC result */
    return (LPC_ADC->ADDR2 >> 4) & 0xFFFU;
}

/* Display temperature and warning */
void display_temperature(unsigned int temp)
{
    whole = temp / 10U;
    decimal = temp % 10U;

    /* First LCD row: temperature */
    temp1 = 0x80;
    lcd_com();

    sprintf(line, "Temp:%3u.%u C   ", whole, decimal);
    lcd_puts((unsigned char *)line);

    /* Second LCD row: status */
    temp1 = 0xC0;
    lcd_com();

    if (temp > TEMP_THRESHOLD)
    {
        lcd_puts((unsigned char *)"WARNING: HIGH!  ");

        /* Turn buzzer ON */
        LPC_GPIO2->FIOSET = BUZZER_PIN;
    }
    else
    {
        lcd_puts((unsigned char *)"Status: NORMAL  ");

        /* Turn buzzer OFF */
        LPC_GPIO2->FIOCLR = BUZZER_PIN;
    }
}

int main(void)
{
    SystemInit();
    SystemCoreClockUpdate();

    /* Enable ADC peripheral power */
    LPC_SC->PCONP |= (1U << 12);

    /*
       Configure P0.25 as ADC0.2.
       P0.25 function 01 selects AD0.2.
    */
    LPC_PINCON->PINSEL3 &= ~(3U << 18);
    LPC_PINCON->PINSEL3 |=  (1U << 18);

    /* Disable pull-up/pull-down on P0.25 */
    LPC_PINCON->PINMODE3 &= ~(3U << 18);
    LPC_PINCON->PINMODE3 |=  (2U << 18);

    /* ADC peripheral clock = CCLK / 4 */
    LPC_SC->PCLKSEL0 &= ~(3U << 24);

    /*
       ADC configuration:
       Channel 2 selected
       ADC clock divider = 9
       ADC powered on
    */
    LPC_ADC->ADCR = ADC_CHANNEL_2
                  | (9U << 8)
                  | (1U << 21);

    /* Configure P2.0 as GPIO output for buzzer */
    LPC_PINCON->PINSEL4 &= ~(3U << 0);
    LPC_GPIO2->FIODIR |= BUZZER_PIN;
    LPC_GPIO2->FIOCLR = BUZZER_PIN;

    /* Initialize LCD using LCD.h configured for CNC */
    lcd_init();

    while (1)
    {
        adc_value = read_adc();

        /*
           LM35: 10 mV per degree C.
           Assumes ADC reference voltage = 3.3 V.
           Store temperature in tenths of a degree C.
        */
        temperature_x10 =
            (adc_value * 3300U + 2047U) / 4095U;

        display_temperature(temperature_x10);

        /* Delay before the next reading */
        delay_lcd(500000);
    }
}
