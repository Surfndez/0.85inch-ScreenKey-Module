#include <SPI.h>
#include "LCD_Driver.h"
#include "GUI_Paint.h"
#include "image.h"

void setup()
{
  Config_Init();
  LCD_Init();
  LCD_Clear(WHITE);
  LCD_SetBacklight(100);
  Paint_NewImage(LCD_WIDTH, LCD_HEIGHT,0,WHITE);
  Paint_Clear(WHITE);
  Paint_SetRotate(270);
  delay(1000);
  Paint_DrawImage(gImage_40X40,45, 44,40, 40);
  delay(2000);
  Paint_Clear(GREEN);
  delay(2000);
  Paint_Clear(RED);
  delay(2000);
  Paint_Clear(YELLOW);
  pinMode(DEV_KEY_PIN, INPUT_PULLUP);
}
void loop()
{
  CheckKeyPress();
}



/*********************************************************************************************************
  END FILE
*********************************************************************************************************/
