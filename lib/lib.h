
#ifndef LFLAGS

#include <unistd.h> // usleep() close()
#include <stdio.h> // printf()
#include <stdint.h> // spi
#include <stdlib.h> // exit()

#define UBYTE   uint8_t
#define UWORD   uint16_t
#define UDOUBLE uint32_t

#define LFLAGS     0
#define NUM_MAXBUF 4
#define LCD_CS     8
#define LCD_RST    27
#define LCD_DC     25
#define LCD_BL     24

// LCD
#define LCD_CS_0  DEV_Digital_Write(LCD_CS,0)
#define LCD_CS_1  DEV_Digital_Write(LCD_CS,1)
#define LCD_RST_0 DEV_Digital_Write(LCD_RST,0)
#define LCD_RST_1 DEV_Digital_Write(LCD_RST,1)
#define LCD_DC_0  DEV_Digital_Write(LCD_DC,0)
#define LCD_DC_1  DEV_Digital_Write(LCD_DC,1)
#define LCD_BL_0  DEV_Digital_Write(LCD_BL,0)
#define LCD_BL_1  DEV_Digital_Write(LCD_BL,1)

#define KEY_PRESS_PIN   13
#define KEY1_PIN        21
#define KEY2_PIN        20
#define KEY3_PIN        16

UBYTE DEV_ModuleInit();
void DEV_ModuleExit();

void DEV_Digital_Write(UWORD Pin, UBYTE Value);
void DEV_Delay_ms(UDOUBLE xms);

// Buttons
int DEV_Button_Init(); // 0 on success, -1 if the buttons could not be set up
int DEV_Button_WaitPress(int timeout_ms);
int DEV_Button_WaitRelease(UWORD Pin, int timeout_ms); // 1 released, 0 still held at timeout, -1 error
int DEV_Button_Read(UWORD Pin);

void DEV_SPI_WriteByte(uint8_t Value);
void DEV_SPI_Write_nByte(uint8_t *pData, uint32_t Len);
#endif
