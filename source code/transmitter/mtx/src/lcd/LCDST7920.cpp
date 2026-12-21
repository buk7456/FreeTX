
#include "Arduino.h"
#include "GFX.h"
#include "LCDST7920.h"
#include "font.h"
#include "../../config.h"

//asm volatile ("lpm \n" "lpm \n" "lpm \n" "nop \n") is 10 cycles (625 ns at 16 MHz)

/*
The LCD oscillator frequency minimum is 470 kHz according to the datasheet, typical is 530 kHz.
Taking the minimum of 470 kHz, the period is (1 / (470 kHz)) = 2.128 microseconds = 2128 ns.
From empirical tests, the LCD needs at least two oscillator cycles to recognise the EN high state,
and four oscillator cycles to recognise the EN low state.
Thus the minimum delays we need at the microcontroller side are (2/(470k)) and (4/(470k)) seconds,
which rounds to about 70 and 140 cycles respectively. ( 1 cycle is 62.5 ns at 16 MHz)
*/

#define EN_DELAY_HIGHLOW { asm volatile ("lpm \n" "lpm \n" "lpm \n" "nop \n"); \
                           asm volatile ("lpm \n" "lpm \n" "lpm \n" "nop \n"); \
                           asm volatile ("lpm \n" "lpm \n" "lpm \n" "nop \n"); \
                           asm volatile ("lpm \n" "lpm \n" "lpm \n" "nop \n"); \
                           asm volatile ("lpm \n" "lpm \n" "lpm \n" "nop \n"); \
                           asm volatile ("lpm \n" "lpm \n" "lpm \n" "nop \n"); \
                           asm volatile ("lpm \n" "lpm \n" "lpm \n" "nop \n"); }

#define EN_DELAY_LOWHIGH { asm volatile ("lpm \n" "lpm \n" "lpm \n" "nop \n"); \
                           asm volatile ("lpm \n" "lpm \n" "lpm \n" "nop \n"); \
                           asm volatile ("lpm \n" "lpm \n" "lpm \n" "nop \n"); \
                           asm volatile ("lpm \n" "lpm \n" "lpm \n" "nop \n"); \
                           asm volatile ("lpm \n" "lpm \n" "lpm \n" "nop \n"); \
                           asm volatile ("lpm \n" "lpm \n" "lpm \n" "nop \n"); \
                           asm volatile ("lpm \n" "lpm \n" "lpm \n" "nop \n"); \
                           asm volatile ("lpm \n" "lpm \n" "lpm \n" "nop \n"); \
                           asm volatile ("lpm \n" "lpm \n" "lpm \n" "nop \n"); \
                           asm volatile ("lpm \n" "lpm \n" "lpm \n" "nop \n"); \
                           asm volatile ("lpm \n" "lpm \n" "lpm \n" "nop \n"); \
                           asm volatile ("lpm \n" "lpm \n" "lpm \n" "nop \n"); \
                           asm volatile ("lpm \n" "lpm \n" "lpm \n" "nop \n"); \
                           asm volatile ("lpm \n" "lpm \n" "lpm \n" "nop \n"); }

//--------------------------------------------------------------------------------------------------

LCDST7920::LCDST7920(int8_t rs, int8_t en) : GFX(LCDWIDTH, LCDHEIGHT)
{
  _rs = rs;
  _en = en;
}

//--------------------------------------------------------------------------------------------------

// The most basic function, set a single pixel.

void LCDST7920::drawPixel(uint8_t x, uint8_t y, uint8_t color)
{
  if(x >= LCDWIDTH || y >= LCDHEIGHT) 
    return;

  uint16_t idx = ((uint16_t) LCDWIDTH * y + x) / 8;
  if(color)
    dispBuffer[idx] |= (0x80 >> (x & 7));
  else
    dispBuffer[idx] &= ~(0x80 >> (x & 7));
}

//--------------------------------------------------------------------------------------------------

// The most basic function, get a single pixel.

uint8_t LCDST7920::getPixel(uint8_t x, uint8_t y)
{
  if(x >= LCDWIDTH || y >= LCDHEIGHT) 
    return 0;
  
  uint16_t idx = ((uint16_t) LCDWIDTH * y + x) / 8;
  return (dispBuffer[idx] >> (~x & 7)) & 0x1;
}

//--------------------------------------------------------------------------------------------------

//Faster implementation than regular drawVLine
//Portions of code credited to cbm80amiga's ST7567 library https://github.com/cbm80amiga/ST7567_FB

void LCDST7920::drawVLine(uint8_t x, uint8_t y, uint8_t h, uint8_t color)
{
  if(x >= LCDWIDTH) 
    return;
  
  if(h == 0)
    return;
  
  int16_t spill = (int16_t) h - 256 + y;
  if(spill > 0)
  {
    uint8_t hSpill = (spill <= 64) ? spill : 64;
    drawVLine(x, 0, hSpill, color); //recursion
  }
  
  if(y >= LCDHEIGHT)
    return;

  uint8_t y0 = y;
  int16_t y1QQ = (int16_t) y0 + h - 1;
  if(y1QQ >= LCDHEIGHT)
    y1QQ = LCDHEIGHT - 1;
  uint8_t y1 = y1QQ;
  
  uint8_t mask = 0x80 >> (x & 7);
  
  if(color)
  {
    for(uint8_t k = y0; k <= y1; k++) 
      dispBuffer[((uint16_t) LCDWIDTH * k + x) / 8] |= mask;
  }
  else
  {
    for(uint8_t k = y0; k <= y1; k++) 
      dispBuffer[((uint16_t) LCDWIDTH * k + x) / 8] &= ~mask;
  }
}

//--------------------------------------------------------------------------------------------------

//Faster implementation than regular drawHLine
//Portions of code credited to cbm80amiga's ST7567 library https://github.com/cbm80amiga/ST7567_FB

void LCDST7920::drawHLine(uint8_t x, uint8_t y, uint8_t w, uint8_t color)
{
  if(y >= LCDHEIGHT || w == 0)
    return;
  
  int16_t spill = (int16_t) w - 256 + x;
  if(spill > 0)
  {
    uint8_t wSpill = (spill <= 128) ? spill : 128;
    drawHLine(0, y, wSpill, color); //recursion
  }
  
  if(x >= LCDWIDTH)
    return;

  uint8_t x0 = x;
  int16_t x1QQ = (int16_t) x0 + w - 1;
  if(x1QQ >= LCDWIDTH)
    x1QQ = LCDWIDTH - 1;
  uint8_t x1 = x1QQ;

  uint16_t yadd = (y * LCDWIDTH) / 8;

  uint8_t x8s = x0 / 8;
  uint8_t x8e = x1 / 8;

  const uint8_t xstab[8] = {0xff, 0x7f, 0x3f, 0x1f, 0x0f, 0x07, 0x03, 0x01};
  const uint8_t xetab[8] = {0x80, 0xc0, 0xe0, 0xf0, 0xf8, 0xfc, 0xfe, 0xff};

  if(color)
  {
    if(x8s == x8e)
      dispBuffer[yadd + x8s] |= (xstab[x0 & 7] & xetab[x1 & 7]);
    else
    {
      dispBuffer[yadd + x8s] |= xstab[x0 & 7];
      dispBuffer[yadd + x8e] |= xetab[x1 & 7];
    }
    for (uint8_t k = x8s + 1; k < x8e; k++)
      dispBuffer[yadd + k] = 0xff;

  }
  else
  {
    if(x8s == x8e)
      dispBuffer[yadd + x8s] &= ~(xstab[x0 & 7] & xetab[x1 & 7]);
    else
    {
      dispBuffer[yadd + x8s] &= ~xstab[x0 & 7];
      dispBuffer[yadd + x8e] &= ~xetab[x1 & 7];
    }
    for (uint8_t k = x8s + 1; k < x8e; k++)
      dispBuffer[yadd + k] = 0x00;
  }
}

//--------------------------------------------------------------------------------------------------

// Faster implementation of drawChar
// 5x7 font
void LCDST7920::drawChar(uint8_t x, uint8_t y, unsigned char c, uint8_t color)
{
  const uint8_t FONT_W = 5;
  const uint8_t FONT_H = 8;

  uint8_t w = FONT_W; // visible columns
  uint8_t jStart = 0; // first font row to draw
  uint8_t jStop = FONT_H; // one past the last font row to draw

  // Shifts depend on the original x, so compute them before any clipping.
  uint8_t sShift = x % 8;
  uint8_t eShift = 8 - sShift;

  bool hasXStart = true;

  // Horizontal clipping. A "negative" x arrives as 256 - p.
  if(x >= LCDWIDTH)
  {
    uint8_t p = (255 - x) + 1; // columns hanging off the left edge
    if(p >= w)
      return;
    x = 0;
    w -= p;
    hasXStart = false; // the glyph's first byte is off-screen
  }
  else if(x > LCDWIDTH - FONT_W)
  {
    w = LCDWIDTH - x;  // columns hanging off the right edge
  }

  // Vertical clipping. A "negative" y arrives as 256 - p.
  if(y >= LCDHEIGHT)
  {
    uint8_t p = (255 - y) + 1; // rows hanging off the top edge
    if(p >= FONT_H)
      return;
    y = 0;
    jStart = p; // skip the hidden top rows
  }
  else if(y > LCDHEIGHT - FONT_H)
  {
    jStop = LCDHEIGHT - y; // draw only the visible top rows
  }

  // Start and end horizontal 'page' (buffer byte column).
  uint8_t xs = x / 8;
  uint8_t xe = (x + w - 1) / 8;

  bool drawStart = hasXStart;
  bool drawEnd   = !hasXStart || (xe != xs);

  // Index of the character in the font table.
  uint16_t cc = (uint16_t) 8 * c;

  // Write to the display buffer.
  for(uint8_t j = jStart; j < jStop; j++)
  {
    uint8_t line   = pgm_read_byte(&font_hh[cc + j]);
    uint16_t offset = (uint16_t)(y + j - jStart) * (LCDWIDTH / 8);

    if(drawStart)
    {
      uint8_t bits = line >> sShift;
      if(color)
        dispBuffer[offset + xs] |= bits;
      else
        dispBuffer[offset + xs] &= ~bits;
    }
    if(drawEnd)
    {
      uint8_t bits = line << eShift;
      if(color)
        dispBuffer[offset + xe] |= bits;
      else
        dispBuffer[offset + xe] &= ~bits;
    }
  }
}

//--------------------------------------------------------------------------------------------------

void LCDST7920::begin()
{
  pinMode(_rs, OUTPUT);
  pinMode(_en, OUTPUT);

  //set port as output port
  DDRx_LCD_DATA = 0xFF;

  //Set ports and masks
  rsPort = portOutputRegister(digitalPinToPort(_rs));
  rsPinMask = digitalPinToBitMask(_rs);

  enPort = portOutputRegister(digitalPinToPort(_en));
  enPinMask = digitalPinToBitMask(_en);
  
  //initialise LCD
  
  delay(100);
  
  lcdCommand(0x30);      // set 8 bit operation and basic instruction set
  delayMicroseconds(200);
  lcdCommand(0x0C);      // display on cursor off and char blink off
  delayMicroseconds(200);   
  lcdCommand(0x06);      // entry mode set
  delayMicroseconds(200);  
  lcdCommand(0x01);      // display clear
  delay(2);        
  lcdCommand(0x34);      // Select extended instruction set
  delayMicroseconds(200);
  lcdCommand(0x36);      // Graphic display ON
  delayMicroseconds(200);
  lcdCommand(0x02);      // Graphic display ON
  delayMicroseconds(200);
  
  //interlacing
  isInterlacedScan = false;
}

//--------------------------------------------------------------------------------------------------

void LCDST7920::setInterlace(bool enabled)
{
  if(enabled)
    isInterlacedScan = true;
  else //Progressive scan
    isInterlacedScan = false; 
}

//--------------------------------------------------------------------------------------------------

void LCDST7920::clearDisplay() //Clear frame buffer
{
  memset(dispBuffer, 0, sizeof(dispBuffer));
  cursor_y = cursor_x = 0; //These are in GFX lib
}

//--------------------------------------------------------------------------------------------------

void LCDST7920::display()
{
  uint16_t dataIdx = 0;

  // progressive scan
  uint8_t jStart = 0, jEnd = 31, jStep = 1;
  
  // interlaced scan
  /*   
  if(isInterlacedScan)
  {
    static bool even;
    even = !even;
    if(even) {jStart = 0; jEnd = 30; jStep = 2;}
    else     {jStart = 1; jEnd = 31; jStep = 2;}
  } 
  */
  if(isInterlacedScan)
  {
    // Here we use an extreme form of interlacing since this LCD is relatively slow.
    // We divide the screen into four portions, and we update only one portion at every call of the display function. 

    // Method 1
    /*
    static uint8_t qq = 0;
    jStart = 0 + (qq % 4);
    jEnd = 28 + (qq % 4);
    jStep = 4;
    qq++;
    */
    
    // Method 2
    // This produces less noticeable visual artifacts (combing, etc.)
    static uint8_t qq = 0;
    jStart = 8 * (qq % 4);
    jEnd = jStart + 7;
    jStep = 1;
    qq++;
  }

  for(uint8_t j = jStart; j <= jEnd; j += jStep)
  {
    //set GDRAM address. Vertical address first, followed by horizontal address
    delayMicroseconds(100); //tried 80 and less, they do not work, display becomes glitchy.
    lcdCommand(0b10000000 | j);
    // delayMicroseconds(100); //not necessary
    lcdCommand(0b10000000 | 0);
    delayMicroseconds(100);

    dataIdx = (uint16_t) j * 16;

    for(uint8_t i = 0; i < 16; i++)
    {
      *rsPort |= rsPinMask; //rs high
      PORTx_LCD_DATA = dispBuffer[dataIdx++];
      *enPort |= enPinMask;  //EN high
      EN_DELAY_HIGHLOW;      //Delay 
      *enPort &= ~enPinMask; //EN low 
      EN_DELAY_LOWHIGH;      //Delay
    } 
    
    dataIdx = (uint16_t) (j + 32) * 16;
    
    for(uint8_t i = 0; i < 16; i++)
    {
      *rsPort |= rsPinMask; //rs high
      PORTx_LCD_DATA = dispBuffer[dataIdx++];
      *enPort |= enPinMask;  //EN high
      EN_DELAY_HIGHLOW;      //Delay 
      *enPort &= ~enPinMask; //EN low 
      EN_DELAY_LOWHIGH;      //Delay
    } 
  }
}

//--------------------------------------------------------------------------------------------------

inline void LCDST7920::lcdCommand(uint8_t command)
{
  *rsPort &= ~rsPinMask; //rs low
  PORTx_LCD_DATA = command; //write
  *enPort |= enPinMask;   //EN high
  EN_DELAY_HIGHLOW;       //Delay 
  *enPort &= ~enPinMask;  //EN low 
  EN_DELAY_LOWHIGH;       //Delay
}

