/******************************************************************************
**************************Hardware interface layer*****************************
* | file          :   DEV_Config.
* | version     :   V1.0
* | date        :   2017-12-11
* | function    :
    Provide the hardware underlying interface
******************************************************************************/
#include "DEV_Config.h"
#include <SPI.h>

// From Grok
// Clock Speed Guidelines (replace 8000000 with one of these)Many LCD drivers (ST7735, ILI9341, etc.) work reliably at these speeds:

// Desired speed            Use this value  Old equivalent
// 8 MHz                    8000000         ≈ SPI_CLOCK_DIV2 (on 16 MHz AVR)
// 4 MHz                    4000000         SPI_CLOCK_DIV4
// 2 MHz                    2000000         SPI_CLOCK_DIV8
// 1 MHz                    1000000         SPI_CLOCK_DIV16
// Maximum safe (AVR Uno)   8000000         SPI_CLOCK_DIV2 
// Very conservative        1000000         —

#define SPI_CLOCK_DIV2 8000000


/********************************************************************************
  function:    System Init and exit
  note:
    Initialize the communication method
********************************************************************************/
uint8_t System_Init(void)
{
  //set pin
  pinMode(LCD_CS, OUTPUT);
  pinMode(LCD_RST, OUTPUT);
  pinMode(LCD_DC, OUTPUT);
  pinMode(LCD_BL,OUTPUT);

  //set Serial
  Serial.begin(115200);
  
  // Grok says these functions are out of date in the Arduino SPI library as of IDE v1.6.0 in 2015
  #ifdef HACK
  SPI.setDataMode(SPI_MODE0);
  SPI.setBitOrder(MSBFIRST);
  SPI.setClockDivider(SPI_CLOCK_DIV2);
  #endif

  // Configure SPI settings just for this transaction
  SPI.beginTransaction(SPISettings(8000000, MSBFIRST, SPI_MODE0));

  SPI.begin();

  return 0;
}

void PWM_SetValue(uint16_t value)
{        
    analogWrite(LCD_BL, value);
}

/********************************************************************************
  function:    Hardware interface
  note:
    SPI4W_Write_Byte(value) :
        hardware SPI
    I2C_Write_Byte(value, cmd):
        hardware I2C
********************************************************************************/
void SPI4W_Write_Byte(uint8_t DATA)
{
  SPI.transfer(DATA);
}
uint8_t SPI4W_Read_Byte(uint8_t DATA)
{
  return SPI.transfer(DATA);
}

/********************************************************************************
  function:    Delay function
  note:
    Driver_Delay_ms(xms) : Delay x ms
    Driver_Delay_us(xus) : Delay x us
********************************************************************************/
void Driver_Delay_ms(unsigned long xms)
{
  delay(xms);
}

void Driver_Delay_us(int xus)
{
  for (int j = xus; j > 0; j--);
}
