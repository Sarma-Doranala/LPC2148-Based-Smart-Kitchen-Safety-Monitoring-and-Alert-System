// main.c

#include <lpc21xx.h>
#include "all_defines.h"
#include "all_func.h"
#include "types.h"
#include "lcd_commands.h"

int main()
{
	//---------------------------------------
	//variable declarations
	//---------------------------------------
	s32 hour;
  s32 minute;
  s32 second;
	s32 date;
  s32 month;
  s32 year;
	float temp;
  float gas;
  u32 dval0;
  u32 dval1;
  float eAR0;
	float eAR1;
	u32 temp_alarm_reset = 0;
  u32 gas_alarm_reset  = 0;
	u32 display_mode = 0;     // 0 = Time & Date, 1 = Sensors
  u32 cycle_counter = 0;    // Counter for switching screens
	
	//!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!
  
	Init_LCD();
	WRITE_LCD_CMD(0x01);
	WRITE_LCD_CMD(0x80);
	strLCD("hello");
	delay_s(1);
	WRITE_LCD_CMD(0x01);
	
	Init_KPM();
	Init_RTC();
	Init_ADC();
	Init_Indicators();
	SystemConfig_Init();
	Init_SW1();
	
	//-------------------------------------------------
	//make the leds and buzzer as output pins
	//-------------------------------------------------
	IODIR0 |= (1 << TEMP_LED);
	IODIR0 |= (1 <<GAS_LED);
	IODIR0 |= (1 << BUZZER);
	
	//!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!
	
	RTC_SetTime(00, 00, 00);
	RTC_SetDate(00,00,00);
	while(1)
	{
		//-------------------------------------------------
    //SW1 -> Enter Edit Mode
    //------------------------------------------------- 
		if(SW1_EditRequest())
        {
            if(Password_Check())
            {
                EditMode_Run();
            }
        }
    //!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!
				
		//-----------------------------------------------------------
		//fetch time,date and sensors readings
		//------------------------------------------------------------
		RTC_GetTime(&hour, &minute, &second);
		RTC_GetDate(&date,&month,&year);
		Read_ADC(CH0, &dval0, &eAR0);
    Read_ADC(CH1, &dval1, &eAR1);
    temp = eAR0 * 100;
    gas  = dval1;
		
		//!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!
		
		//-------------------------------------------------
    //SW2 Alarm Reset (Active High: Pressed == 1)
    //------------------------------------------------- 
		if(((IOPIN1 >> SW2_PIN) & 1U) == 0)
        {
            if(temp > temp_threshold)
            {
                temp_alarm_reset = 1;
            }
            if(gas > gas_threshold)
            {
                gas_alarm_reset = 1;
            }

            /* Turn OFF LEDs and Buzzer */
            IOCLR0 = (1U << TEMP_LED);
            IOCLR0 = (1U << GAS_LED);
            IOCLR0 = (1U << BUZZER);

            /* Flash Reset Message on LCD Line 2 */
            WRITE_LCD_CMD(0xC0);
            strLCD("ALARM RESET     ");
            delay_s(1);

            /* Wait for SW2 release (Returns to HIGH / 1) */
            while(((IOPIN1 >> SW2_PIN) & 1U) == 0)
            {
                delay_ms(20);
            }
            delay_ms(200);
        }
		
		//!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!
		
		//-------------------------------------------------
    //Re-arm Alarms When Values Return to Normal
    //------------------------------------------------- 
    if(temp <= temp_threshold)
    {
			temp_alarm_reset = 0;
    }
    if(gas <= gas_threshold)
    {
      gas_alarm_reset = 0;
    }
				
		//!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!
		
		//-------------------------------------------------
		//control active high outputs
		//-------------------------------------------------
		// Temperature LED (Active High)
		if((temp > temp_threshold) && (temp_alarm_reset == 0))
		{
		    IOSET0 = (1U << TEMP_LED); // ON (Active High)
		}
		else
		{
		    IOCLR0 = (1U << TEMP_LED); // OFF (Active High)
		}

		// Gas LED (Active High)
		if((gas > gas_threshold) && (gas_alarm_reset == 0))
		{
		    IOSET0 = (1U << GAS_LED);  // ON (Active High)
		}
		else
		{
		    IOCLR0 = (1U << GAS_LED);  // OFF (Active High)
		}

		// Buzzer (Active High)
		if(((temp > temp_threshold) && (temp_alarm_reset == 0)) ||
		   ((gas > gas_threshold) && (gas_alarm_reset == 0)))
		{
		    IOSET0 = (1U << BUZZER);   // ON (Active High)
		}
		else
		{
		    IOCLR0 = (1U << BUZZER);   // OFF (Active High)
		}
				
		//!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!
				
		//------------------------------------------------------------
		//display the things on LCD
		//------------------------------------------------------------
		cycle_counter++;
		if(cycle_counter >= 5)
		{
			cycle_counter = 0;
			display_mode ^= 1;
			WRITE_LCD_CMD(0x01);
		}
		if(display_mode == 0)
		{
			WRITE_LCD_CMD(0x80);
			strLCD("T. ");
			RTC_DisplayTime(hour,minute,second);
			strLCD("        ");
			WRITE_LCD_CMD(0xC0);
			strLCD("D. ");
			RTC_DisplayDate(date,month,year);
			strLCD("  ");
		}
		else
		{
			WRITE_LCD_CMD(0x80);
			strLCD("Temp: ");
			numLCD((u32)temp);
			WRITE_LCD_DATA(0xDF); //degree symbol
			WRITE_LCD_DATA('C');
			strLCD("       ");
			WRITE_LCD_CMD(0xC0);
			strLCD("Gas: ");
			numLCD(gas);
			strLCD(" ppm");
			
			//!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!
		}
		 delay_ms(200);
	}
}