// all_func.c

#include "all_defines.h"
#include "all_func.h"
#include "types.h"
#include <lpc21xx.h>
#include "lcd_commands.h"

//!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!

//-------------------------------------------------------------------------------
//ADC functions definetions
//-------------------------------------------------------------------------------
// initialisation of ADC
void Init_ADC(void)
{
	// make p0.27 to p0.30 as gpio pins
	PINSEL1 &= ~(255 <<((27 - 16)*2));
	// cfg p0.27 as the analog input 0 pin AINO
	PINSEL1 |= AIN0;
	// cfg p0.28 as analog input 1 AIN1
	PINSEL1 |= AIN1;
	ADCR = 1 << PDN_BIT | CLKDIV_VALUE << CLKDIV;
}
// used to read the sensor readings
void Read_ADC(unsigned int chno, unsigned int *dval, float *eAR)
{
	// need to clear the previous channel values first
	ADCR &= ~(255 << 0);
	// select channel 1 and start conversion
	ADCR |= 1 << chno | 1 << START_CONV;
	// wait for 3 usec
	delay_us(3);
	//check the done bit status
	while (((ADDR >> DONE_BIT)&1) == 0);
	//stop the conversion
	ADCR &= ~(1<<START_CONV);
	// extract 10 bit digital output
	*dval = ((ADDR >> RESULT) & 1023);
	// find eAR value
	*eAR = (3.3/1023)*(*dval);
}

//!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!

//-----------------------------------------------------------------
//password and sensors threshold values with masked display
//-----------------------------------------------------------------
u32 Password_Check(void)
{
    u32 entered_password;
    u32 attempt_count = 0;
    u32 key;
    int digits;

    while(1)
    {
        /* -------------------------------------------------
           Password Screen
           ------------------------------------------------- */
        WRITE_LCD_CMD(0x01);
        WRITE_LCD_CMD(0x80);
        strLCD("EDIT MODE");
        WRITE_LCD_CMD(0xC0);
        strLCD("PASS: ");

        /* -------------------------------------------------
           Read Password with Masked Display (* effect)
           ------------------------------------------------- */
        entered_password = 0;
        digits = 0;
        
        while(digits < 4) // Assuming a 4-digit password
        {
            key = KeyScan(); // Uses your existing KeyScan function
            
            if(key >= '0' && key <= '9')
            {
                // 1. Display the actual digit briefly
                WRITE_LCD_DATA(key);
                delay_ms(300); // Brief moment to see the number
                
                // 2. Move cursor back by 1 position and overwrite with '*'
                WRITE_LCD_CMD(0x10); 
                WRITE_LCD_DATA('*');
                
                // 3. Accumulate password value
                entered_password = (entered_password * 10) + (key - '0');
                digits++;
            }
        }

        /* -------------------------------------------------
           Check Password
           ------------------------------------------------- */
        if(entered_password == DEFAULT_PASSWORD)
        {
            WRITE_LCD_CMD(0x01);
            WRITE_LCD_CMD(0x80);
            strLCD("Access Granted");
            delay_s(2);
            return 1;
        }

        /* -------------------------------------------------
           Wrong Password
           ------------------------------------------------- */
        attempt_count++;
        WRITE_LCD_CMD(0x01);
        WRITE_LCD_CMD(0x80);
        strLCD("Access Denied");
        delay_s(2);

        /* -------------------------------------------------
           Lock after 3 attempts
           ------------------------------------------------- */
        if(attempt_count >= MAX_PASSWORD_ATTEMPTS)
        {
            WRITE_LCD_CMD(0x01);
            WRITE_LCD_CMD(0x80);
            strLCD("System Locked");
            delay_s(LOCK_TIME_SECONDS);
            attempt_count = 0;
        }
    }
}

//!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!

//----------------------------------------------------------
//pin connect block function defination
//----------------------------------------------------------
void cfgportpin(unsigned int portno, unsigned int pinno, unsigned int pinfunc)
{
	if(portno == 0)
	{
		if(pinno < 16)
		{
			PINSEL0 = (PINSEL0 &~(3 << (pinno*2))) | (pinfunc << (pinno*2));
		}
		else if (pinno >= 16 && pinno <= 31)
		{
			PINSEL1 = (PINSEL1 &~ (3 << ((pinno - 16)*2))) | (pinfunc << ((pinno-16)*2));
		}
	}
}

//!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!

//--------------------------------------------------------------
//switch 1 functions definations
//--------------------------------------------------------------
volatile u32 sw1_edit_request = 0;
/* EINT0 Interrupt Service Routine */
void EINT0_ISR(void) __irq
{
    sw1_edit_request = 1;
    /* Clear EINT0 interrupt */
    EXTINT = 0x01;
    /* End of interrupt */
    VICVectAddr = 0;
}
/* Initialize SW1 as EINT0 */
void Init_SW1(void)
{
    /* P0.1 configured as EINT0 */
    PINSEL0 &= ~(3 << 2);
    PINSEL0 |=  (1 << 2);
    /* EINT0 configured as edge triggered */
    EXTMODE |= (1 << 0);
    /* Falling edge trigger */
    EXTPOLAR &= ~(1 << 0);
    /* Clear any pending EINT0 interrupt */
    EXTINT = (1 << 0);
    /* Enable EINT0 in VIC */
    VICIntSelect &= ~(1 << EINT0_CHANNEL);
    VICVectAddr0 = (u32)EINT0_ISR;
    VICVectCntl0 = 0x20 | EINT0_CHANNEL;
    VICIntEnable |= (1 << EINT0_CHANNEL);
}
/* Check whether SW1 requested Edit Mode */
u32 SW1_EditRequest(void)
{
    if(sw1_edit_request == 1)
    {
        sw1_edit_request = 0;
        return 1;
    }
    return 0;
}

//!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!

//------------------------------------------------------------
//systemconfig functions definations
//------------------------------------------------------------
u32 temp_threshold;
u32 gas_threshold;
void SystemConfig_Init(void)
{
    temp_threshold = DEFAULT_TEMP_THRESHOLD;
    gas_threshold  = DEFAULT_GAS_THRESHOLD;
}

//!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!

//-------------------------------------------------------------
//delay functions definations
//-------------------------------------------------------------
void delay_us (unsigned int dlyus)
{
	for(dlyus *= 12; dlyus > 0; dlyus--);
}
void delay_ms (unsigned int dlyms)
{
	for(dlyms *= 12000; dlyms >0; dlyms--);
}
void delay_s (unsigned int dlys)
{
	for(dlys *= 12000000; dlys > 0; dlys--);
}

//!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!

//------------------------------------------------------------
//RTC functions definations
//------------------------------------------------------------
unsigned char *week[] =
{
    "SUN",
    "MON",
    "TUE",
    "WED",
    "THU",
    "FRI",
    "SAT"
};
void Init_RTC(void) 
{
    // Disable and reset the RTC
    CCR = RTC_RESET;
    // Set prescaler integer and fractional parts
    PREINT = PREINT_VAL;
    PREFRAC = PREFRAC_VAL;
    // Enable the RTC
    CCR = RTC_ENABLE | RTC_CLKSRC;
    // Enable the RTC with external clock source
    CCR = RTC_ENABLE | RTC_CLKSRC;
}
/* Set Time */
void RTC_SetTime(u32 hour, u32 minute, u32 second)
{
    HOUR = hour;
    MIN  = minute;
    SEC  = second;
}
/* Get Time */
void RTC_GetTime(s32 *hour, s32 *minute, s32 *second)
{
    *hour   = HOUR;
    *minute = MIN;
    *second = SEC;
}
/* Display Time */
void RTC_DisplayTime(u32 hour, u32 minute, u32 second)
{
    //WRITE_LCD_CMD(0x80);
    WRITE_LCD_DATA(hour / 10 + 48);
    WRITE_LCD_DATA(hour % 10 + 48);
    WRITE_LCD_DATA(':');
    WRITE_LCD_DATA(minute / 10 + 48);
    WRITE_LCD_DATA(minute % 10 + 48);
    WRITE_LCD_DATA(':');
    WRITE_LCD_DATA(second / 10 + 48);
    WRITE_LCD_DATA(second % 10 + 48);
}
/* Set Date */
void RTC_SetDate(u32 date, u32 month, u32 year)
{
    DOM   = date;
    MONTH = month;
    YEAR  = year;
}
/* Get Date */
void RTC_GetDate(s32 *date, s32 *month, s32 *year)
{
    *date  = DOM;
    *month = MONTH;
    *year  = YEAR;
}
/* Display Date */
void RTC_DisplayDate(u32 date, u32 month, u32 year)
{
    //WRITE_LCD_CMD(GOTO_LINE2_POSO);
    WRITE_LCD_DATA(date / 10 + 48);
    WRITE_LCD_DATA(date % 10 + 48);
    WRITE_LCD_DATA('/');
    WRITE_LCD_DATA(month / 10 + 48);
    WRITE_LCD_DATA(month % 10 + 48);
    WRITE_LCD_DATA('/');
    numLCD(year);
}
/* Set Day */
void RTC_SetDay(u32 dow)
{
    DOW = dow;
}
/* Get Day */
void RTC_GetDay(s32 *dow)
{
    *dow = DOW;
}
/* Display Day */
void RTC_DisplayDay(u32 day)
{
    WRITE_LCD_CMD(0x80 + 10);
    strLCD(week[day]);
}

//!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!

//-------------------------------------------------------------------
//cfg leds, switches and buzzer pins functions declarations
//-------------------------------------------------------------------
void Init_Indicators(void)
{
    /* -------------------------------------------------
       Configure LEDs and Buzzer
       P0.23 -> Temperature LED
       P0.24 -> Gas LED
       P0.25 -> Buzzer
       ------------------------------------------------- */
    PINSEL1 &= ~(3 << 14)|(3 << 16)|(3 << 18);

    IODIR0 |= (1 << TEMP_LED);
    IODIR0 |= (1 << GAS_LED);
    IODIR0 |= (1 << BUZZER);

    /* Initially OFF */
    IOCLR0 = (1 << TEMP_LED);
    IOCLR0 = (1 << GAS_LED);
    IOCLR0 = (1 << BUZZER);

    /* -------------------------------------------------
       Configure SW2
       P1.24 as GPIO input
       ------------------------------------------------- */
    PINSEL2 &= ~(1 << 3);
    IODIR1 &= ~(1 << SW2_PIN);
}