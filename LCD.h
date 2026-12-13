
#ifndef LCD_H
#define LCD_H

#include <LPC17xx.h>

/* LCD connected through CNC */

#define RS_CTRL  (1U << 19)   /* P0.19 - CNC pin 5 */
#define EN_CTRL  (1U << 20)   /* P0.20 - CNC pin 6 */

/* D4=P0.15, D5=P0.16, D6=P0.17, D7=P0.18 */
#define DT_CTRL  0x00078000U

static unsigned long int temp1 = 0;
static unsigned long int temp2 = 0;

static unsigned char flag1 = 0;
static unsigned char flag2 = 0;

void lcd_init(void);
void lcd_write(void);
void lcd_com(void);
void lcd_puts(unsigned char *str);
void port_write(void);
void delay_lcd(unsigned int r1);

static unsigned long int init_command[] =
{
    0x30, 0x30, 0x30, 0x20,
    0x28, 0x0C, 0x06, 0x01, 0x80
};

void lcd_init(void)
{
    unsigned int i;

    /* Configure P0.15 as GPIO */
    LPC_PINCON->PINSEL0 &= ~(3U << 30);

    /* Configure P0.16-P0.20 as GPIO */
    LPC_PINCON->PINSEL1 &= ~(0x3FFU);

    /* Configure only LCD pins as outputs */
    LPC_GPIO0->FIODIR |= DT_CTRL | RS_CTRL | EN_CTRL;

    LPC_GPIO0->FIOCLR = DT_CTRL | RS_CTRL | EN_CTRL;

    delay_lcd(100000);

    flag1 = 0;

    for (i = 0; i < 9; i++)
    {
        temp1 = init_command[i];
        lcd_write();
        delay_lcd(50000);
    }
}

void lcd_write(void)
{
    if (flag1 == 1)
    {
        flag2 = 0;
    }
    else if ((temp1 == 0x30) || (temp1 == 0x20))
    {
        flag2 = 1;
    }
    else
    {
        flag2 = 0;
    }

    /* Upper nibble: D4-D7 on P0.15-P0.18 */
    temp2 = (temp1 & 0xF0U) << 11;
    port_write();

    if (flag2 == 0)
    {
        /* Lower nibble */
        temp2 = (temp1 & 0x0FU) << 15;
        port_write();
    }
}

void lcd_com(void)
{
    flag1 = 0;
    lcd_write();
}

void lcd_puts(unsigned char *str)
{
    flag1 = 1;

    while (*str != '\0')
    {
        temp1 = *str;
        lcd_write();
        str++;
    }
}

void port_write(void)
{
    /* Update only the LCD data pins */
    LPC_GPIO0->FIOCLR = DT_CTRL;
    LPC_GPIO0->FIOSET = temp2 & DT_CTRL;

    if (flag1 == 0)
        LPC_GPIO0->FIOCLR = RS_CTRL;
    else
        LPC_GPIO0->FIOSET = RS_CTRL;

    LPC_GPIO0->FIOSET = EN_CTRL;
    delay_lcd(25);

    LPC_GPIO0->FIOCLR = EN_CTRL;
    delay_lcd(30000);
}

void delay_lcd(unsigned int r1)
{
    volatile unsigned int r;

    for (r = 0; r < r1; r++)
    {
        /* Software delay */
    }
}

#endif
