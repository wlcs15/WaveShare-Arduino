#include "DEV_Config.h"
#include "LCD_Driver.h"
#include "LCD_GUI.h"
#include "LCD_Touch.h"
#include <SPI.h> // Added for the Serial print functions


void setup()
{
  System_Init();

  Serial.println("4inch TFT Touch Shield Touch Demo");
  Serial.println("Init...");
  LCD_SCAN_DIR Lcd_ScanDir = SCAN_DIR_DFT;    //SCAN_DIR_DFT = D2U_L2R
  LCD_Init( Lcd_ScanDir, 200);  

  Serial.println("Init Touch Pad...");
  TP_Init( Lcd_ScanDir );
  TP_GetAdFac();
  TP_Dialog();

  Serial.println("Drawing...");
}

void loop()
{
  // Recommended by Grok to solve Touch Screen not functional
  if (TP_Scan(0)) {  // or whatever the scan call is
    Serial.print("X: "); Serial.print(sTP_DEV.Xpoint);
    Serial.print(" Y: "); Serial.print(sTP_DEV.Ypoint);
    Serial.println();
    }

  delay(100);
  TP_DrawBoard();
}

/*********************************************************************************************************
  END FILE
*********************************************************************************************************/

