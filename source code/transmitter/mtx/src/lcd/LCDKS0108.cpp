
#include "Arduino.h"
#include "GFX.h"
#include "LCDKS0108.h"
#include "font.h"
#include "../../config.h"

//uncomment the following line if the chip select pins are active low
#define CS_ACTIVE_LOW  

//asm volatile ("lpm \n" "lpm \n" "lpm \n" "nop \n") is 10 cycles (625 ns at 16 MHz)
//If the display is glitchy, you may need to increase the delays below.

#define EN_DELAY_HIGHLOW { asm volatile ("lpm \n" "lpm \n" "lpm \n" "nop \n"); \
                           asm volatile ("lpm \n" "lpm \n" "lpm \n" "nop \n"); }

#define EN_DELAY_LOWHIGH { asm volatile ("lpm \n" "lpm \n" "lpm \n" "nop \n"); \
                           asm volatile ("lpm \n" "lpm \n" "lpm \n" "nop \n"); \
                           asm volatile ("lpm \n" "lpm \n" "lpm \n" "nop \n"); \
                           asm volatile ("lpm \n" "lpm \n" "lpm \n" "nop \n"); \
                           asm volatile ("lpm \n" "lpm \n" "lpm \n" "nop \n"); \
                           asm volatile ("lpm \n" "lpm \n" "lpm \n" "nop \n"); }

#define START_LINE    0b11000000
#define SET_Y_ADDRESS 0b01000000
#define SET_PAGE      0b10111000
#define DISP_ON       0b00111111
#define DISP_OFF      0b00111110

//--------------------------------------------------------------------------------------------------

LCDKS0108::LCDKS0108(int8_t rs, int8_t en, int8_t cs1, int8_t cs2) : GFX(LCDWIDTH, LCDHEIGHT)
{
  _rs = rs;
  _en = en;
  _cs1 = cs1;
  _cs2 = cs2;
}

//--------------------------------------------------------------------------------------------------

// The most basic function, set a single pixel.

void LCDKS0108::drawPixel(uint8_t x, uint8_t y, uint8_t color)
{
  if(x >= LCDWIDTH || y >= LCDHEIGHT) 
    return;
  uint16_t idx = (uint16_t) LCDWIDTH * (y / 8) + x;
  if(color)
    dispBuffer[idx] |= (1 << (y % 8));
  else
    dispBuffer[idx] &= ~(1 << (y % 8));
}

//--------------------------------------------------------------------------------------------------

// The most basic function, get a single pixel.

uint8_t LCDKS0108::getPixel(uint8_t x, uint8_t y)
{
  if(x >= LCDWIDTH || y >= LCDHEIGHT) 
    return 0;
  uint16_t idx = (uint16_t) LCDWIDTH * (y / 8) + x;
  return (dispBuffer[idx] >> (y % 8)) & 0x1;
}

//--------------------------------------------------------------------------------------------------

//Faster implementation than regular drawVLine
//Portions of code credited to cbm80amiga's ST7567 library https://github.com/cbm80amiga/ST7567_FB

void LCDKS0108::drawVLine(uint8_t x, uint8_t y, uint8_t h, uint8_t color)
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

  //Determine the start and end page in the display buffer (0 to 7). The display buffer is divided
  //into 8 pages, just like the LCD's RAM, with each page containing 128 bytes (columns).
  uint8_t y8s = y0 / 8; //start page
  uint8_t y8e = y1 / 8; //end page
  
  const uint8_t ystab[8] = {0xff, 0xfe, 0xfc, 0xf8, 0xf0, 0xe0, 0xc0, 0x80};
  const uint8_t yetab[8] = {0x01, 0x03, 0x07, 0x0f, 0x1f, 0x3f, 0x7f, 0xff};
  
  if(color)
  {
    if(y8s==y8e) 
      dispBuffer[y8s*LCDWIDTH+x] |= (ystab[y0&7] & yetab[y1&7]);
    else 
    { 
      dispBuffer[y8s*LCDWIDTH+x] |= ystab[y0&7]; 
      dispBuffer[y8e*LCDWIDTH+x] |= yetab[y1&7]; 
      for(uint8_t page = y8s + 1; page < y8e; page++)        
        dispBuffer[page*LCDWIDTH+x] = 0xff;
    }
  }
  else
  {
    if(y8s==y8e) 
      dispBuffer[y8s*LCDWIDTH+x] &= ~(ystab[y0&7] & yetab[y1&7]);
    else 
    { 
      dispBuffer[y8s*LCDWIDTH+x] &= ~ystab[y0&7]; 
      dispBuffer[y8e*LCDWIDTH+x] &= ~yetab[y1&7]; 
      for(uint8_t page = y8s + 1; page < y8e; page++) 
        dispBuffer[page*LCDWIDTH+x] = 0x00;
    }
  }
}

//--------------------------------------------------------------------------------------------------

//Faster implementation than regular drawHLine
//Achieves speed by eliminating calls to drawPixel() in the loops.

void LCDKS0108::drawHLine(uint8_t x, uint8_t y, uint8_t w, uint8_t color)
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
  
  uint8_t mask = 1 << (y & 7);
  uint8_t *ptr = &dispBuffer[(y / 8) * LCDWIDTH + x0];
  if(color)
  {
    for(uint8_t k = x0; k <= x1; k++)
      *ptr++ |= mask;
  }
  else
  {
    for(uint8_t k = x0; k <= x1; k++)
      *ptr++ &= ~mask;
  }
}

//--------------------------------------------------------------------------------------------------

// Faster implementation of drawChar
// 5x7 font 

void LCDKS0108::drawChar(uint8_t x, uint8_t y, unsigned char c, uint8_t color)
{
  const uint8_t FONT_W = 5;
  const uint8_t FONT_H = 8;

  uint8_t w = FONT_W; // visible columns
  uint8_t skip = 0; // font columns hidden off the left edge

  // Horizontal clipping. A "negative" x arrives as 256 - p.
  if(x >= LCDWIDTH)
  {
    uint8_t p = (255 - x) + 1; // columns hanging off the left edge
    if(p >= w)
      return;
    x = 0;
    w -= p;
    skip = p; // start reading the font at column p
  }
  else if(x > LCDWIDTH - FONT_W)
  {
    w = LCDWIDTH - x; // columns hanging off the right edge
  }

  // Vertical clipping. A "negative" y arrives as 256 - p.
  // Each buffer byte is a column of 8 pixels with bit 0 at the top, so a glyph column
  // is written to the start page with a left shift, and the bits that spill over go to
  // the next page with a right shift.
  uint16_t sOffset, eOffset; // buffer offset of the start page and end page
  uint8_t sShift = 0, eShift;
  bool drawStart = true;
  bool drawEnd;

  if(y >= LCDHEIGHT)
  {
    uint8_t p = (255 - y) + 1; // rows hanging off the top edge
    if(p >= FONT_H)
      return;
    // shifting right by p discards the hidden top rows.
    drawStart = false;
    drawEnd = true;
    eOffset = 0;
    eShift = p;
    sOffset = 0;
  }
  else
  {
    sOffset = (uint16_t)(y / 8) * LCDWIDTH;
    sShift = y % 8;
    eOffset = sOffset + LCDWIDTH;
    eShift = 8 - sShift;
    // Needs a second page only if the glyph straddles two pages and one exists.
    // Bits shifted past bit 7 are truncated on store, which clips the bottom edge.
    drawEnd = (sShift != 0) && ((y / 8) < (LCDHEIGHT / 8 - 1));
  }

  // Index of the character in the font table, skipping any hidden left columns.
  uint16_t cc = (uint16_t) FONT_W * c + skip;

  // Write to the display buffer, one glyph column at a time.
  for(uint8_t i = 0; i < w; i++, x++)
  {
    uint8_t line = pgm_read_byte(&font[cc + i]);

    if(drawStart)
    {
      uint8_t bits = line << sShift;
      if(color)
        dispBuffer[sOffset + x] |= bits;
      else
        dispBuffer[sOffset + x] &= ~bits;
    }
    if(drawEnd)
    {
      uint8_t bits = line >> eShift;
      if(color)
        dispBuffer[eOffset + x] |= bits;
      else
        dispBuffer[eOffset + x] &= ~bits;
    }
  }
}

//--------------------------------------------------------------------------------------------------

//This low level function directly writes to the LCD, skipping the frame buffer altogether.
//It comes in handy when we want speed.

void LCDKS0108::writePageColumn(uint8_t page, uint8_t column, uint8_t val)
{
  //Page 0 to 7, column 0 to 127
  page &= 0x07;
  column &= 0x7f;
  
  setPage(page);
  lcdCommand(SET_Y_ADDRESS | column); //set column
  
  //rs high
  *rsPort |= rsPinMask;

  if(column < 64)
  {
    //enable chip1, disable chip2
    #if defined (CS_ACTIVE_LOW)
    *cs1Port &= ~cs1PinMask;  
    *cs2Port |= cs2PinMask;
    #else
    *cs1Port |= cs1PinMask;  
    *cs2Port &= ~cs2PinMask; 
    #endif
  }
  else
  {
    //enable chip2, disable chip1
    #if defined (CS_ACTIVE_LOW)
      *cs2Port &= ~cs2PinMask;
      *cs1Port |= cs1PinMask;
    #else 
      *cs2Port |= cs2PinMask; 
      *cs1Port &= ~cs1PinMask;
    #endif
  }
  
  PORTx_LCD_DATA = val;  //write
  *enPort |= enPinMask;  //EN high
  EN_DELAY_HIGHLOW;      //Delay 
  *enPort &= ~enPinMask; //EN low 
  EN_DELAY_LOWHIGH;      //Delay
}

//--------------------------------------------------------------------------------------------------

void LCDKS0108::begin()
{
  pinMode(_rs, OUTPUT);
  pinMode(_en, OUTPUT);
  pinMode(_cs1, OUTPUT);
  pinMode(_cs2, OUTPUT);
  
  //set port as output port
  DDRx_LCD_DATA = 0xFF;

  //Set ports and masks
  rsPort = portOutputRegister(digitalPinToPort(_rs));
  rsPinMask = digitalPinToBitMask(_rs);

  enPort = portOutputRegister(digitalPinToPort(_en));
  enPinMask = digitalPinToBitMask(_en);

  cs1Port = portOutputRegister(digitalPinToPort(_cs1));
  cs1PinMask = digitalPinToBitMask(_cs1);
  
  cs2Port = portOutputRegister(digitalPinToPort(_cs2));
  cs2PinMask = digitalPinToBitMask(_cs2);

  //initialise LCD
  lcdCommand(DISP_ON);
  lcdCommand(START_LINE);
  
  //interlacing
  isInterlacedScan = false;
}

//--------------------------------------------------------------------------------------------------

void LCDKS0108::setPage(uint8_t page)
{
  lcdCommand(SET_PAGE | page);
  lcdCommand(SET_Y_ADDRESS);
}

//--------------------------------------------------------------------------------------------------

void LCDKS0108::setInterlace(bool enabled)
{
  if(enabled)
    isInterlacedScan = true;
  else //Progressive scan
    isInterlacedScan = false; 
}

//--------------------------------------------------------------------------------------------------

void LCDKS0108::clearDisplay() //Clear frame buffer
{
  memset(dispBuffer, 0, sizeof(dispBuffer));
  cursor_y = cursor_x = 0; //These are in GFX lib
}

//--------------------------------------------------------------------------------------------------

void LCDKS0108::display()
{
  //Progressive scan
  uint8_t startPage = 0, endPage = 7, step = 1;
  uint16_t dataIdx = 0;
  
  //Interlaced scan
  /*
  With interlacing, we alternate between sending the odd and even pages.
  There are a total of 8 pages (0 to 7), but for interlace we only send half of these,
  thus we in essence halve the time taken compared to full frame (progressive scan). 
  The catch however is that the half frames are not exactly halves of the same image, 
  and they can be significantly different when there is fast motion, or when the scene changes. 
  However as long as the display() function is being called at a fast enough rate 
  say greater than 50x a second, interlacing artifacts (especially combing) 
  wont be noticeable to the eye.
  */
  if(isInterlacedScan)
  {
    static bool even;
    even = !even;
    if(even){startPage = 0; endPage = 6; step = 2; dataIdx = 0;}
    else    {startPage = 1; endPage = 7; step = 2; dataIdx = 128;}
  }

  //Output to the physical display
  for(uint8_t page = startPage; page <= endPage; page += step)
  {
    setPage(page);
    
    //rs high
    *rsPort |= rsPinMask; 

    //enable chip1, disable chip2
    #if defined (CS_ACTIVE_LOW)
    *cs1Port &= ~cs1PinMask;  
    *cs2Port |= cs2PinMask;
    #else
    *cs1Port |= cs1PinMask;  
    *cs2Port &= ~cs2PinMask; 
    #endif
    
    /*     
    for(uint8_t column = 0; column < 128; column++)
    {
      if(column == 64)
      {
        //enable chip2, disable chip1
      #if defined (CS_ACTIVE_LOW)
        *cs2Port &= ~cs2PinMask;
        *cs1Port |= cs1PinMask;
      #else 
        *cs2Port |= cs2PinMask; 
        *cs1Port &= ~cs1PinMask;
      #endif
      }
      
      PORTx_LCD_DATA = dispBuffer[dataIdx++]; //write
      *enPort |= enPinMask;  //EN high
      EN_DELAY_HIGHLOW;      //Delay 
      *enPort &= ~enPinMask; //EN low 
      EN_DELAY_LOWHIGH;      //Delay
    }
    */

    
    //Unrolled loop version
    //this saves about 0.6 ms in progressive scan mode
    //at the expense of a few bytes more flash memory usage
    for(uint8_t column = 0; column < 128; column += 8)
    {
      if(column == 64)
      {
        //enable chip2, disable chip1
      #if defined (CS_ACTIVE_LOW)
        *cs2Port &= ~cs2PinMask;
        *cs1Port |= cs1PinMask;
      #else 
        *cs2Port |= cs2PinMask; 
        *cs1Port &= ~cs1PinMask;
      #endif
      }
      
      PORTx_LCD_DATA = dispBuffer[dataIdx++]; //write
      *enPort |= enPinMask;  //EN high
      EN_DELAY_HIGHLOW;      //Delay 
      *enPort &= ~enPinMask; //EN low 
      EN_DELAY_LOWHIGH;      //Delay
      
      PORTx_LCD_DATA = dispBuffer[dataIdx++]; //write
      *enPort |= enPinMask;  //EN high
      EN_DELAY_HIGHLOW;      //Delay 
      *enPort &= ~enPinMask; //EN low 
      EN_DELAY_LOWHIGH;      //Delay
      
      PORTx_LCD_DATA = dispBuffer[dataIdx++]; //write
      *enPort |= enPinMask;  //EN high
      EN_DELAY_HIGHLOW;      //Delay 
      *enPort &= ~enPinMask; //EN low 
      EN_DELAY_LOWHIGH;      //Delay
      
      PORTx_LCD_DATA = dispBuffer[dataIdx++]; //write
      *enPort |= enPinMask;  //EN high
      EN_DELAY_HIGHLOW;      //Delay 
      *enPort &= ~enPinMask; //EN low 
      EN_DELAY_LOWHIGH;      //Delay
      
      PORTx_LCD_DATA = dispBuffer[dataIdx++]; //write
      *enPort |= enPinMask;  //EN high
      EN_DELAY_HIGHLOW;      //Delay 
      *enPort &= ~enPinMask; //EN low 
      EN_DELAY_LOWHIGH;      //Delay
      
      PORTx_LCD_DATA = dispBuffer[dataIdx++]; //write
      *enPort |= enPinMask;  //EN high
      EN_DELAY_HIGHLOW;      //Delay 
      *enPort &= ~enPinMask; //EN low 
      EN_DELAY_LOWHIGH;      //Delay
      
      PORTx_LCD_DATA = dispBuffer[dataIdx++]; //write
      *enPort |= enPinMask;  //EN high
      EN_DELAY_HIGHLOW;      //Delay 
      *enPort &= ~enPinMask; //EN low 
      EN_DELAY_LOWHIGH;      //Delay
      
      PORTx_LCD_DATA = dispBuffer[dataIdx++]; //write
      *enPort |= enPinMask;  //EN high
      EN_DELAY_HIGHLOW;      //Delay 
      *enPort &= ~enPinMask; //EN low 
      EN_DELAY_LOWHIGH;      //Delay
    }

    if(isInterlacedScan)
      dataIdx += 128;
  }
}

//--------------------------------------------------------------------------------------------------

inline void LCDKS0108::lcdCommand(uint8_t command)
{
//enable both controllers
#if defined (CS_ACTIVE_LOW)
  *cs1Port &= ~cs1PinMask;
  *cs2Port &= ~cs2PinMask;
#else
  *cs1Port |= cs1PinMask;
  *cs2Port |= cs2PinMask;
#endif
  
  //rs low
  *rsPort &= ~rsPinMask;
 
  PORTx_LCD_DATA = command; //write
  *enPort |= enPinMask;   //EN high
  EN_DELAY_HIGHLOW;       //Delay 
  *enPort &= ~enPinMask;  //EN low 
  EN_DELAY_LOWHIGH;       //Delay
}

