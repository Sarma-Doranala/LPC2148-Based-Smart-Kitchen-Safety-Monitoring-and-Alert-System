#include "all_func.h"
#include "types.h"
#include "all_defines.h"
#include "lcd_commands.h"

// Global tracker to handle different field lengths matching "u32 ReadLiveNum(void)"
static int expected_digits = 2;

// Helper function to read numbers live with visibility and a small delay
u32 ReadLiveNum(void)
{
    u32 value = 0;
    u32 key;
    int count = 0;
    
    while(count < expected_digits)
    {
        key = KeyScan(); // Scan the keypad for a key press
        
        if(key >= '0' && key <= '9')
        {
            // Echo the pressed digit to the LCD immediately
            WRITE_LCD_DATA(key);
            value = (value * 10) + (key - '0');
            count++;
            
            // Small delay so each entered digit remains visible clearly
            delay_ms(200); // Adjust this delay (in milliseconds) if needed
        }
    }
    
    // Short pause after completing the full entry before the screen changes
    delay_ms(500);
    return value;
}

void EditMode_Run(void)
{
    u32 choice;
    u32 hour;
    u32 minute;
    u32 second;
    u32 date;
    u32 month;
    u32 year;
    u32 threshold;
    
    while(1)
    {
        /* -------------------------------------------------
           Check SW1 to exit Edit Mode
           ------------------------------------------------- */
        if(SW1_EditRequest())
        {
            WRITE_LCD_CMD(0x01);
            WRITE_LCD_CMD(0x80);
            strLCD("Exit Edit Mode");
            delay_s(2);
            return;
        }
        
        /* -------------------------------------------------
           Edit Mode Menu (Expanded for Date)
           ------------------------------------------------- */
        WRITE_LCD_CMD(0x01);
        WRITE_LCD_CMD(0x80);
        strLCD("1.Time 2.Date");
        WRITE_LCD_CMD(0xC0);
        strLCD("3.LM35 4.MQ2 5.Exit");
        
        WRITE_LCD_CMD(0x8D); 
        expected_digits = 1; // Menu choice is 1 digit
        choice = ReadLiveNum();
        
        switch(choice)
        {
            /* -------------------------------------------------
               1. Edit Time
               ------------------------------------------------- */
            case 1:
                WRITE_LCD_CMD(0x01);
                WRITE_LCD_CMD(0x80);
                strLCD("Enter Hour:");
                WRITE_LCD_CMD(0xC0);
                expected_digits = 2; // Hour takes 2 digits
                hour = ReadLiveNum();
                if(hour > 23)
                {
                    WRITE_LCD_CMD(0x01);
                    WRITE_LCD_CMD(0x80);
                    strLCD("Invalid Hour");
                    delay_s(2);
                    break;
                }
                
                WRITE_LCD_CMD(0x01);
                WRITE_LCD_CMD(0x80);
                strLCD("Enter Minute:");
                WRITE_LCD_CMD(0xC0);
                expected_digits = 2; // Minute takes 2 digits
                minute = ReadLiveNum();
                if(minute > 59)
                {
                    WRITE_LCD_CMD(0x01);
                    WRITE_LCD_CMD(0x80);
                    strLCD("Invalid Minute");
                    delay_s(2);
                    break;
                }
                
                WRITE_LCD_CMD(0x01);
                WRITE_LCD_CMD(0x80);
                strLCD("Enter Second:");
                WRITE_LCD_CMD(0xC0);
                expected_digits = 2; // Second takes 2 digits
                second = ReadLiveNum();
                if(second > 59)
                {
                    WRITE_LCD_CMD(0x01);
                    WRITE_LCD_CMD(0x80);
                    strLCD("Invalid Second");
                    delay_s(2);
                    break;
                }
                
                RTC_SetTime(hour, minute, second);
                WRITE_LCD_CMD(0x01);
                WRITE_LCD_CMD(0x80);
                strLCD("Time Updated");
                delay_s(2);
                break;

            /* -------------------------------------------------
               2. Edit Date
               ------------------------------------------------- */
            case 2:
                WRITE_LCD_CMD(0x01);
                WRITE_LCD_CMD(0x80);
                strLCD("Enter Day:");
                WRITE_LCD_CMD(0xC0);
                expected_digits = 2; // Day takes 2 digits
                date = ReadLiveNum();
                if(date < 1 || date > 31)
                {
                    WRITE_LCD_CMD(0x01);
                    WRITE_LCD_CMD(0x80);
                    strLCD("Invalid Day");
                    delay_s(2);
                    break;
                }
                
                WRITE_LCD_CMD(0x01);
                WRITE_LCD_CMD(0x80);
                strLCD("Enter Month:");
                WRITE_LCD_CMD(0xC0);
                expected_digits = 2; // Month takes 2 digits
                month = ReadLiveNum();
                if(month < 1 || month > 12)
                {
                    WRITE_LCD_CMD(0x01);
                    WRITE_LCD_CMD(0x80);
                    strLCD("Invalid Month");
                    delay_s(2);
                    break;
                }
                
                WRITE_LCD_CMD(0x01);
                WRITE_LCD_CMD(0x80);
                strLCD("Enter Year:");
                WRITE_LCD_CMD(0xC0);
                expected_digits = 4; // Year takes 4 digits
                year = ReadLiveNum();
                if(year > 9999)
                {
                    WRITE_LCD_CMD(0x01);
                    WRITE_LCD_CMD(0x80);
                    strLCD("Invalid Year");
                    delay_s(2);
                    break;
                }
                
                RTC_SetDate(date, month, year);
                WRITE_LCD_CMD(0x01);
                WRITE_LCD_CMD(0x80);
                strLCD("Date Updated");
                delay_s(2);
                break;

            /* -------------------------------------------------
               3. Edit LM35 Threshold
               ------------------------------------------------- */
            case 3:
                WRITE_LCD_CMD(0x01);
                WRITE_LCD_CMD(0x80);
                strLCD("LM35 Threshold:");
                WRITE_LCD_CMD(0xC0);
                expected_digits = 3; // Up to 3 digits
                threshold = ReadLiveNum();
                if(threshold > 100)
                {
                    WRITE_LCD_CMD(0x01);
                    WRITE_LCD_CMD(0x80);
                    strLCD("Invalid Value");
                    delay_s(2);
                    break;
                }
                temp_threshold = threshold;
                WRITE_LCD_CMD(0x01);
                WRITE_LCD_CMD(0x80);
                strLCD("LM35 Updated");
                delay_s(2);
                break;

            /* -------------------------------------------------
               4. Edit MQ2 Threshold
               ------------------------------------------------- */
            case 4:
                WRITE_LCD_CMD(0x01);
                WRITE_LCD_CMD(0x80);
                strLCD("MQ2 Threshold:");
                WRITE_LCD_CMD(0xC0);
                expected_digits = 4; // Up to 4 digits
                threshold = ReadLiveNum();
                if(threshold > 1023)
                {
                    WRITE_LCD_CMD(0x01);
                    WRITE_LCD_CMD(0x80);
                    strLCD("Invalid Value");
                    delay_s(2);
                    break;
                }
                gas_threshold = threshold;
                WRITE_LCD_CMD(0x01);
                WRITE_LCD_CMD(0x80);
                strLCD("MQ2 Updated");
                delay_s(2);
                break;

            /* -------------------------------------------------
               5. Exit Edit Mode
               ------------------------------------------------- */
            case 5:
                WRITE_LCD_CMD(0x01);
                WRITE_LCD_CMD(0x80);
                strLCD("Exit Edit Mode");
                delay_s(2);
                return;

            /* -------------------------------------------------
               Invalid Option
               ------------------------------------------------- */
            default:
                WRITE_LCD_CMD(0x01);
                WRITE_LCD_CMD(0x80);
                strLCD("Invalid Option");
                delay_s(2);
                break;
        }
    }
}