#include "ui_128x64.h"

#if defined (UI_128X64)

void ui_handler_system_settings()
{
  switch(theScreen)
  {
    case SCREEN_SYSTEM_MENU:
      {
        drawHeader_Menu(mainMenu[MAIN_MENU_SYSTEM]);
        
        static uint8_t topItem = 1, highlightedItem = 1;

        menuInitialise();
        menuAddItem(systemMenu[SYSTEM_MENU_RF], SYSTEM_MENU_RF, NULL);
        menuAddItem(systemMenu[SYSTEM_MENU_SOUND], SYSTEM_MENU_SOUND, NULL);
        menuAddItem(systemMenu[SYSTEM_MENU_BACKLIGHT], SYSTEM_MENU_BACKLIGHT, NULL);
        menuAddItem(systemMenu[SYSTEM_MENU_APPEARANCE], SYSTEM_MENU_APPEARANCE, NULL);
        menuAddItem(systemMenu[SYSTEM_MENU_MISCELLANEOUS], SYSTEM_MENU_MISCELLANEOUS, NULL);
        menuAddItem(systemMenu[SYSTEM_MENU_HARDWARE], SYSTEM_MENU_HARDWARE, NULL);
        menuAddItem(systemMenu[SYSTEM_MENU_SECURITY], SYSTEM_MENU_SECURITY, NULL);
        menuAddItem(systemMenu[SYSTEM_MENU_DEBUG], SYSTEM_MENU_DEBUG, NULL);
        menuDraw(&topItem, &highlightedItem);

        if(menuSelectedItemID == SYSTEM_MENU_RF) changeToScreen(SCREEN_RF);
        else if(menuSelectedItemID == SYSTEM_MENU_SOUND) changeToScreen(SCREEN_SOUND);
        else if(menuSelectedItemID == SYSTEM_MENU_BACKLIGHT) changeToScreen(SCREEN_BACKLIGHT);
        else if(menuSelectedItemID == SYSTEM_MENU_APPEARANCE) changeToScreen(SCREEN_APPEARANCE);
        else if(menuSelectedItemID == SYSTEM_MENU_MISCELLANEOUS) changeToScreen(SCREEN_MISCELLANEOUS);
        else if(menuSelectedItemID == SYSTEM_MENU_HARDWARE)
        {
          if(!isEmptyStr(Sys.password, sizeof(Sys.password))) 
            changeToScreen(SCREEN_UNLOCK_HARDWARE_MENU); //prompt to enter password first
          else //no password specified, don't prompt
            changeToScreen(SCREEN_HARDWARE_MENU);
        }
        else if(menuSelectedItemID == SYSTEM_MENU_SECURITY)
        {
          if(!isEmptyStr(Sys.password, sizeof(Sys.password))) 
            changeToScreen(SCREEN_UNLOCK_SECURITY); //prompt to enter password first
          else //no password specified, don't prompt
            changeToScreen(SCREEN_SECURITY);
        }
        else if(menuSelectedItemID == SYSTEM_MENU_DEBUG)
        {
          if(!isEmptyStr(Sys.password, sizeof(Sys.password))) 
            changeToScreen(SCREEN_UNLOCK_DEBUG); //prompt to enter password first
          else //no password specified, don't prompt
            changeToScreen(SCREEN_DEBUG);
        }

        //exit
        if(heldButton == KEY_SELECT)
        {
          if(!Sys.rememberMenuPosition)
          {
            topItem = 1;
            highlightedItem = 1;
          }
          changeToScreen(SCREEN_MAIN_MENU);
        }
      }
      break;
      
    case SCREEN_RF:
      {
        drawHeader(systemMenu[SYSTEM_MENU_RF]);
        
        display.setCursor(0, 9);
        display.print(F("RF output:"));
        drawCheckbox(72, 9, Sys.rfEnabled);
      
        display.setCursor(0, 18);
        display.print(F("RF power:"));
        display.setCursor(72, 18);
        display.print(findStringInIdStr(enum_RFpower, Sys.rfPower));

        changeFocusOnUpDown(2);
        toggleEditModeOnSelectClicked();
        drawCursor(64, focusedItem * 9);
        
        //edit
        if(focusedItem == 1)
          Sys.rfEnabled = incDec(Sys.rfEnabled, 0, 1, INCDEC_WRAP, INCDEC_PRESSED);
        else if(focusedItem == 2)
          Sys.rfPower = incDec(Sys.rfPower, 0, RF_POWER_COUNT - 1, INCDEC_NOWRAP, INCDEC_SLOW);
        
        //exit
        if(heldButton == KEY_SELECT)
          changeToScreen(SCREEN_SYSTEM_MENU);
      }
      break;
      
    case SCREEN_SOUND:
      {
        drawHeader(systemMenu[SYSTEM_MENU_SOUND]);
        
        enum {
          ITEM_SOUND_ENABLED,
          ITEM_SOUND_ON_INACTIVITY,
          ITEM_SOUND_SWITCHES,
          ITEM_SOUND_KNOBS,
          ITEM_SOUND_KEYS,
          ITEM_SOUND_TRIMS,
          ITEM_TRIM_TONE_FREQ_MODE,
          
          ITEM_COUNT
        };
        
        uint8_t listItemIDs[ITEM_COUNT]; 
        uint8_t listItemCount = 0;
        
        //add item Ids to the list of Ids
        for(uint8_t i = 0; i < sizeof(listItemIDs); i++)
        {
          if(!Sys.soundEnabled && i > ITEM_SOUND_ENABLED)
            continue;
          listItemIDs[listItemCount++] = i;
        }
        
        //handle navigation
        changeFocusOnUpDown(listItemCount);
        static uint8_t topItem = 1;
        if(focusedItem < topItem)
          topItem = focusedItem;
        while(focusedItem >= topItem + 6)
          topItem++;
        toggleEditModeOnSelectClicked();
        
        //fill list and edit items
        for(uint8_t line = 0; line < 6 && line < listItemCount; line++)
        {
          uint8_t ypos = 9 + line*9;
          if(focusedItem == topItem + line)
            drawCursor(64, ypos);
          
          if((topItem - 1 + line) >= listItemCount)
            break;
          
          uint8_t itemID = listItemIDs[topItem - 1 + line];
          bool edit = (itemID == listItemIDs[focusedItem - 1] && isEditMode);
          
          display.setCursor(0, ypos);
          switch(itemID)
          {
            case ITEM_SOUND_ENABLED:
              {
                display.print(F("Enable:")); 
                drawCheckbox(72, ypos, Sys.soundEnabled);
                if(edit) 
                  Sys.soundEnabled = incDec(Sys.soundEnabled, 0, 1, INCDEC_WRAP, INCDEC_PRESSED);
              }
              break;

            case ITEM_SOUND_ON_INACTIVITY:
              {
                display.print(F("Inactvty:")); 
                drawCheckbox(72, ypos, Sys.soundOnInactivity);
                if(edit) 
                  Sys.soundOnInactivity = incDec(Sys.soundOnInactivity, 0, 1, INCDEC_WRAP, INCDEC_PRESSED);
              }
              break;
              
            case ITEM_SOUND_SWITCHES:
              {
                display.print(F("Switches:"));
                drawCheckbox(72, ypos, Sys.soundSwitches);
                if(edit)
                  Sys.soundSwitches = incDec(Sys.soundSwitches, 0, 1, INCDEC_WRAP, INCDEC_PRESSED);
              }
              break;
              
            case ITEM_SOUND_KNOBS:
              {
                display.print(F("Knobs:"));
                drawCheckbox(72, ypos, Sys.soundKnobCenter);
                if(edit)
                  Sys.soundKnobCenter = incDec(Sys.soundKnobCenter, 0, 1, INCDEC_WRAP, INCDEC_PRESSED);
              }
              break;
              
            case ITEM_SOUND_KEYS:
              {
                display.print(F("Keys:"));
                drawCheckbox(72, ypos, Sys.soundKeys);
                if(edit)
                  Sys.soundKeys = incDec(Sys.soundKeys, 0, 1, INCDEC_WRAP, INCDEC_PRESSED);
              }
              break;
              
            case ITEM_SOUND_TRIMS:
              {
                display.print(F("Trims:"));
                drawCheckbox(72, ypos, Sys.soundTrims);
                if(edit)
                  Sys.soundTrims = incDec(Sys.soundTrims, 0, 1, INCDEC_WRAP, INCDEC_PRESSED);
              }
              break;
            
            case ITEM_TRIM_TONE_FREQ_MODE:
              {
                display.print(F("Trim tone:"));
                display.setCursor(72, ypos);
                display.print(findStringInIdStr(enum_TrimToneFreqMode, Sys.trimToneFreqMode));
                if(edit)
                  Sys.trimToneFreqMode = incDec(Sys.trimToneFreqMode, 0, TRIM_TONE_FREQ_MODE_COUNT - 1, INCDEC_WRAP, INCDEC_SLOW);
              }
              break;
          }
        }
        
        //Draw scroll bar
        drawScrollBar(127, 9, listItemCount, topItem, 6, 6 * 9);
        
        //exit
        if(heldButton == KEY_SELECT)
          changeToScreen(SCREEN_SYSTEM_MENU);
      }
      break;
      
    case SCREEN_BACKLIGHT:
      {
        drawHeader(systemMenu[SYSTEM_MENU_BACKLIGHT]);
        
        display.setCursor(0, 9);
        display.print(F("Enable:"));
        drawCheckbox(72, 9, Sys.backlightEnabled);
        
        if(Sys.backlightEnabled)
        {
          changeFocusOnUpDown(5);
          
          display.setCursor(0, 18);
          display.print(F("Brightness:"));
          display.setCursor(72, 18);
          display.print(Sys.backlightBrightness);
          display.print(F("%"));
          
          display.setCursor(0, 27);
          display.print(F("Timeout:"));
          display.setCursor(72, 27);
          display.print(findStringInIdStr(enum_BacklightTimeout, Sys.backlightTimeout));
          
          display.setCursor(0, 36);
          display.print(F("Wake up:"));
          display.setCursor(72, 36);
          display.print(findStringInIdStr(enum_BacklightWakeup, Sys.backlightWakeup));
          
          display.setCursor(0, 45);
          display.print(F("Key filter:"));
          drawCheckbox(72, 45, Sys.backlightSuppressFirstKey);
        }
        
        toggleEditModeOnSelectClicked();
        drawCursor(64, focusedItem * 9);
        
        //edit
        if(focusedItem == 1)
          Sys.backlightEnabled = incDec(Sys.backlightEnabled, 0, 1, INCDEC_WRAP, INCDEC_PRESSED);
        else if(focusedItem == 2)
          Sys.backlightBrightness = incDec(Sys.backlightBrightness, 10, 100, INCDEC_NOWRAP, INCDEC_NORMAL);
        else if(focusedItem == 3)
          Sys.backlightTimeout = incDec(Sys.backlightTimeout, 0, BACKLIGHT_TIMEOUT_COUNT - 1, INCDEC_WRAP, INCDEC_SLOW);
        else if(focusedItem == 4)
          Sys.backlightWakeup = incDec(Sys.backlightWakeup, 0, BACKLIGHT_WAKEUP_COUNT - 1, INCDEC_WRAP, INCDEC_SLOW);
        else if(focusedItem == 5)
          Sys.backlightSuppressFirstKey = incDec(Sys.backlightSuppressFirstKey, 0, 1, INCDEC_WRAP, INCDEC_PRESSED);
        
        //exit
        if(heldButton == KEY_SELECT)
          changeToScreen(SCREEN_SYSTEM_MENU);
      }
      break;
      
    case SCREEN_APPEARANCE:
      {
        drawHeader(systemMenu[SYSTEM_MENU_APPEARANCE]);
        
        enum {
          ITEM_SHOW_MENU_ICONS,
          ITEM_KEEP_MENU_POSITION,
          ITEM_USE_DENSER_MENUS,
          ITEM_USE_ROUND_CORNERS,
          ITEM_ENABLE_ANIMATIONS,
          ITEM_AUTOHIDE_TRIMS,
          ITEM_USE_WIDE_SCROLLBARS,
          ITEM_ALWAYS_SHOW_HOURS_FOR_TIMERS,
          ITEM_USE_NUMERICAL_BATTERY_INDICATOR,
          ITEM_SHOW_WELCOME_MSG,
          ITEM_SHOW_SPLASH_SCREEN,
          
          ITEM_COUNT
        };
        
        //handle navigation
        changeFocusOnUpDown(ITEM_COUNT); 
        static uint8_t topItem = 1;
        if(focusedItem < topItem)
          topItem = focusedItem;
        while(focusedItem >= topItem + 6)
          topItem++;
        toggleEditModeOnSelectClicked();
        
        //fill list and edit items
        for(uint8_t line = 0; line < 6 && line < ITEM_COUNT; line++)
        {
          uint8_t ypos = 9 + line*9;
          if(focusedItem == topItem + line)
            drawCursor(94, ypos);
          
          if((topItem - 1 + line) >= ITEM_COUNT)
            break;
          
          uint8_t itemID = topItem - 1 + line;
          bool edit = (itemID == focusedItem - 1 && isEditMode);
          
          display.setCursor(0, ypos);
          switch(itemID)
          {
            case ITEM_SHOW_MENU_ICONS:
              {
                display.print(F("Menu icons:")); 
                drawCheckbox(102, ypos, Sys.showMenuIcons);
                if(edit) 
                  Sys.showMenuIcons = incDec(Sys.showMenuIcons, 0, 1, INCDEC_WRAP, INCDEC_PRESSED);
              }
              break;
              
            case ITEM_KEEP_MENU_POSITION:
              {
                display.print(F("Keep menu pstn:")); 
                drawCheckbox(102, ypos, Sys.rememberMenuPosition);
                if(edit) 
                  Sys.rememberMenuPosition = incDec(Sys.rememberMenuPosition, 0, 1, INCDEC_WRAP, INCDEC_PRESSED);
              }
              break;

            case ITEM_USE_DENSER_MENUS:
              {
                display.print(F("Denser menus:")); 
                drawCheckbox(102, ypos, Sys.useDenserMenus);
                if(edit) 
                  Sys.useDenserMenus = incDec(Sys.useDenserMenus, 0, 1, INCDEC_WRAP, INCDEC_PRESSED);
              }
              break;
              
            case ITEM_USE_ROUND_CORNERS:
              {
                display.print(F("Round corners:")); 
                drawCheckbox(102, ypos, Sys.useRoundRect);
                if(edit) 
                  Sys.useRoundRect = incDec(Sys.useRoundRect, 0, 1, INCDEC_WRAP, INCDEC_PRESSED);
              }
              break;
              
            case ITEM_ENABLE_ANIMATIONS:
              {
                display.print(F("Animations:")); 
                drawCheckbox(102, ypos, Sys.animationsEnabled);
                if(edit) 
                  Sys.animationsEnabled = incDec(Sys.animationsEnabled, 0, 1, INCDEC_WRAP, INCDEC_PRESSED);
              }
              break;
              
            case ITEM_AUTOHIDE_TRIMS:
              {
                display.print(F("Autohide trims:")); 
                drawCheckbox(102, ypos, Sys.autohideTrims);
                if(edit) 
                  Sys.autohideTrims = incDec(Sys.autohideTrims, 0, 1, INCDEC_WRAP, INCDEC_PRESSED);
              }
              break;
            
            case ITEM_SHOW_SPLASH_SCREEN:
              {
                display.print(F("Splash screen:")); 
                drawCheckbox(102, ypos, Sys.showSplashScreen);
                if(edit) 
                  Sys.showSplashScreen = incDec(Sys.showSplashScreen, 0, 1, INCDEC_WRAP, INCDEC_PRESSED);
              }
              break;
            
            case ITEM_SHOW_WELCOME_MSG:
              {
                display.print(F("Welcome msg:")); 
                drawCheckbox(102, ypos, Sys.showWelcomeMessage);
                if(edit) 
                  Sys.showWelcomeMessage = incDec(Sys.showWelcomeMessage, 0, 1, INCDEC_WRAP, INCDEC_PRESSED);
              }
              break;

            case ITEM_USE_NUMERICAL_BATTERY_INDICATOR:
              {
                display.print(F("Numeric Batt V:")); 
                drawCheckbox(102, ypos, Sys.useNumericalBatteryIndicator);
                if(edit) 
                  Sys.useNumericalBatteryIndicator = incDec(Sys.useNumericalBatteryIndicator, 0, 1, INCDEC_WRAP, INCDEC_PRESSED);
              }
              break;

            case ITEM_ALWAYS_SHOW_HOURS_FOR_TIMERS:
              {
                display.print(F("Always show hr:"));
                drawCheckbox(102, ypos, Sys.alwaysShowHours);
                if(edit)
                  Sys.alwaysShowHours = incDec(Sys.alwaysShowHours, 0, 1, INCDEC_WRAP, INCDEC_PRESSED);
              }
              break;
            
            case ITEM_USE_WIDE_SCROLLBARS:
              {
                display.print(F("Wide scrollbars:")); 
                drawCheckbox(102, ypos, Sys.useWideScrollbars);
                if(edit) 
                  Sys.useWideScrollbars = incDec(Sys.useWideScrollbars, 0, 1, INCDEC_WRAP, INCDEC_PRESSED);
              }
              break;
          }
        }
        
        //scrollbar
        drawScrollBar(127, 9, ITEM_COUNT, topItem, 6, 6 * 9);

        //exit
        if(heldButton == KEY_SELECT)
          changeToScreen(SCREEN_SYSTEM_MENU);
      }
      break;

    case SCREEN_MISCELLANEOUS:
      {
        drawHeader(systemMenu[SYSTEM_MENU_MISCELLANEOUS]);
        
        enum {
          ITEM_AUTOSELECT_INPUT,
          ITEM_MIXER_TEMPLATES,
          ITEM_DEFAULT_CHANNEL_ORDER,
          ITEM_INACTIVITY_MINUTES,
          
          ITEM_SUBHEADING_GNSS_UNITS,
          ITEM_DEFAULT_GNSS_UNITS,
          ITEM_CUSTOM_GNSS_DISTANCE_UNITS,
          ITEM_CUSTOM_GNSS_SPEED_UNITS,
          ITEM_CUSTOM_GNSS_ALTITUDE_UNITS,
          ITEM_CUSTOM_GNSS_UNITS_FIRST = ITEM_CUSTOM_GNSS_DISTANCE_UNITS,
          ITEM_CUSTOM_GNSS_UNITS_LAST = ITEM_CUSTOM_GNSS_ALTITUDE_UNITS,
          
          ITEM_COUNT
        };
        
        uint8_t listItemIDs[ITEM_COUNT]; 
        uint8_t listItemCount = 0;
        
        //add item Ids to the list of Ids
        for(uint8_t i = 0; i < sizeof(listItemIDs); i++)
        {
          if(Sys.defaultGnssUnits != GNSS_DEFAULT_UNITS_CUSTOM 
              && i >= ITEM_CUSTOM_GNSS_UNITS_FIRST 
              && i <= ITEM_CUSTOM_GNSS_UNITS_LAST)
          {
            continue;
          }
          listItemIDs[listItemCount++] = i;
        }

        //handle navigation
        do {
          changeFocusOnUpDown(listItemCount);
        } while(listItemIDs[focusedItem - 1] == ITEM_SUBHEADING_GNSS_UNITS);
        static uint8_t topItem = 1;
        if(focusedItem < topItem)
          topItem = focusedItem;
        while(focusedItem >= topItem + 6)
          topItem++;
        
        toggleEditModeOnSelectClicked();
        
        //fill list and edit items
        for(uint8_t line = 0; line < 6 && line < listItemCount; line++)
        {
          uint8_t ypos = 9 + line*9;
          
          if((topItem - 1 + line) >= listItemCount)
            break;
          
          uint8_t itemID = listItemIDs[topItem - 1 + line];
          bool isFocused = (itemID == listItemIDs[focusedItem - 1]);
          bool edit = (isFocused && isEditMode);
          
          display.setCursor(0, ypos);
          switch(itemID)
          {
            case ITEM_AUTOSELECT_INPUT:
              {
                display.print(F("Autoslct input:"));
                drawCheckbox(102, ypos, Sys.autoSelectMovedControl);
                if(isFocused)
                  drawCursor(94, ypos);
                if(edit)                  
                  Sys.autoSelectMovedControl = incDec(Sys.autoSelectMovedControl, 0, 1, INCDEC_WRAP, INCDEC_PRESSED);
              }
              break;
            
            case ITEM_MIXER_TEMPLATES:
              {
                display.print(F("Mixer templts:"));
                drawCheckbox(102, ypos, Sys.mixerTemplatesEnabled);
                if(isFocused)
                  drawCursor(94, ypos);
                if(edit)                  
                  Sys.mixerTemplatesEnabled = incDec(Sys.mixerTemplatesEnabled, 0, 1, INCDEC_WRAP, INCDEC_PRESSED);
              }
              break;
              
            case ITEM_DEFAULT_CHANNEL_ORDER:
              {
                display.print(F("Dflt Ch order:"));
                display.setCursor(102, ypos);
                if(Sys.mixerTemplatesEnabled)
                {
                  //make the string for the channel order
                  char tmpStr[5];
                  tmpStr[getChannelIdx('A')] = 'A';
                  tmpStr[getChannelIdx('E')] = 'E';
                  tmpStr[getChannelIdx('T')] = 'T';
                  tmpStr[getChannelIdx('R')] = 'R';
                  tmpStr[4] = '\0';
                  display.print(tmpStr);
                }
                else
                  display.print(F("N/A"));
                if(isFocused)
                  drawCursor(94, ypos);
                if(edit && Sys.mixerTemplatesEnabled) 
                {
                  //there are 4P4 = 4! = 24 possible arrangements. So our range is 0 to 23.  
                  Sys.defaultChannelOrder = incDec(Sys.defaultChannelOrder, 0, 23, INCDEC_WRAP, INCDEC_SLOW);
                }
              }
              break;
              
            case ITEM_INACTIVITY_MINUTES:
              {
                display.print(F("Inactvty mins:"));
                display.setCursor(102, ypos);
                display.print(Sys.inactivityMinutes);
                if(isFocused)
                  drawCursor(94, ypos);
                if(edit)                  
                  Sys.inactivityMinutes = incDec(Sys.inactivityMinutes, 1, 240, INCDEC_NOWRAP, INCDEC_SLOW, INCDEC_NORMAL);
              }
              break;
              
            case ITEM_SUBHEADING_GNSS_UNITS:
              {
                drawSubheader(PSTR("GNSS units"), ypos);
              }
              break;
              
            case ITEM_DEFAULT_GNSS_UNITS:
              {
                display.print(F("Default:"));
                display.setCursor(66, ypos);
                display.print(findStringInIdStr(enum_DefaultGNSSUnits, Sys.defaultGnssUnits));
                if(isFocused)
                  drawCursor(58, ypos);
                if(edit) 
                  Sys.defaultGnssUnits = incDec(Sys.defaultGnssUnits, 0, GNSS_DEFAULT_UNITS_COUNT - 1, INCDEC_WRAP, INCDEC_SLOW);
              }
              break;

            case ITEM_CUSTOM_GNSS_DISTANCE_UNITS:
              {
                display.print(F("Distance:"));
                display.setCursor(66, ypos);
                display.print(findStringInIdStr(enum_DisplayedUnits, Sys.customGnssDistanceUnits));
                if(isFocused)
                  drawCursor(58, ypos);
                if(edit) 
                  Sys.customGnssDistanceUnits = incDec(Sys.customGnssDistanceUnits, UNITS_DISTANCE_FIRST, UNITS_DISTANCE_LAST, INCDEC_WRAP, INCDEC_SLOW);
              }
              break;

            case ITEM_CUSTOM_GNSS_SPEED_UNITS:
              {
                display.print(F("Speed:"));
                display.setCursor(66, ypos);
                display.print(findStringInIdStr(enum_DisplayedUnits, Sys.customGnssSpeedUnits));
                if(isFocused)
                  drawCursor(58, ypos);
                if(edit) 
                  Sys.customGnssSpeedUnits = incDec(Sys.customGnssSpeedUnits, UNITS_SPEED_FIRST, UNITS_SPEED_LAST, INCDEC_WRAP, INCDEC_SLOW);
              }
              break;
              
            case ITEM_CUSTOM_GNSS_ALTITUDE_UNITS:
              {
                display.print(F("Altitude:"));
                display.setCursor(66, ypos);
                display.print(findStringInIdStr(enum_DisplayedUnits, Sys.customGnssAltitudeUnits));
                if(isFocused)
                  drawCursor(58, ypos);
                if(edit && (buttonCode == KEY_UP || buttonCode == KEY_DOWN))
                {
                  do {
                    Sys.customGnssAltitudeUnits = incDec(Sys.customGnssAltitudeUnits, UNITS_DISTANCE_FIRST, UNITS_DISTANCE_LAST, INCDEC_WRAP, INCDEC_SLOW);
                  } while(Sys.customGnssAltitudeUnits != UNITS_METRES && Sys.customGnssAltitudeUnits != UNITS_FEET);
                }
              }
              break;
          }
        }
        
        //Draw scroll bar
        drawScrollBar(127, 9, listItemCount, topItem, 6, 6 * 9);
        
        //exit
        if(heldButton == KEY_SELECT)
          changeToScreen(SCREEN_SYSTEM_MENU);
      }
      break;
      
    case SCREEN_UNLOCK_HARDWARE_MENU:
      {
        validatePassword(SCREEN_HARDWARE_MENU, SCREEN_SYSTEM_MENU);
      }
      break;
      
    case SCREEN_HARDWARE_MENU:
      {
        drawHeader_Menu(systemMenu[SYSTEM_MENU_HARDWARE]);
        
        static uint8_t topItem = 1, highlightedItem = 1;

        menuInitialise();
        menuAddItem(hardwareMenu[HARDWARE_MENU_STICKS], HARDWARE_MENU_STICKS, NULL);
        menuAddItem(hardwareMenu[HARDWARE_MENU_KNOBS], HARDWARE_MENU_KNOBS, NULL);
        menuAddItem(hardwareMenu[HARDWARE_MENU_SWITCHES], HARDWARE_MENU_SWITCHES, NULL);
        menuAddItem(hardwareMenu[HARDWARE_MENU_BATTERY], HARDWARE_MENU_BATTERY, NULL);
        menuDraw(&topItem, &highlightedItem);

        if(menuSelectedItemID == HARDWARE_MENU_STICKS) changeToScreen(SCREEN_STICKS);
        else if(menuSelectedItemID == HARDWARE_MENU_KNOBS) changeToScreen(SCREEN_KNOBS);
        else if(menuSelectedItemID == HARDWARE_MENU_SWITCHES) changeToScreen(SCREEN_SWITCHES); 
        else if(menuSelectedItemID == HARDWARE_MENU_BATTERY) changeToScreen(SCREEN_BATTERY);

        //exit
        if(heldButton == KEY_SELECT)
        {
          if(!Sys.rememberMenuPosition)
          {
            topItem = 1;
            highlightedItem = 1;
          }
          changeToScreen(SCREEN_SYSTEM_MENU);
        }
      }
      break;
      
    case SCREEN_STICKS:
      {
        drawHeader(hardwareMenu[HARDWARE_MENU_STICKS]);

        enum {
          PAGE_START,
          PAGE_AXIS_TYPE,
          PAGE_MOVE_STICKS, 
          PAGE_ADJUST_DEADZONE
        };
        
        static uint8_t page = PAGE_START;
        static bool initialised = false;

        if(!initialised)
        {
          initialised = true;
          focusedItem = 1;
          isEditMode = false;
          page = (lastScreen == SCREEN_HOME) ? PAGE_AXIS_TYPE : PAGE_START;
        }

        uint8_t numItems = NUM_STICK_AXES;
        
        bool allAxesAbsent = false;
        bool hasSelfCenteringAxes = false;
        uint8_t cntrQQ = 0;
        for(uint8_t i = 0; i < NUM_STICK_AXES; i++)
        {
          if(Sys.StickAxis[i].type == STICK_AXIS_ABSENT)
            cntrQQ++;
          else if(Sys.StickAxis[i].type == STICK_AXIS_SELF_CENTERING)
            hasSelfCenteringAxes = true;
        }
        if(cntrQQ == NUM_STICK_AXES)
          allAxesAbsent = true;
        
        static uint8_t topItem;
        static bool viewInitialised = false;
        
        switch(page)
        {
          case PAGE_START:
            {
              display.setCursor(0, 9);
              display.print(F("Calibrtn:"));
              display.setCursor(78, 9);
              display.print(F("[Start]"));
              
              display.setCursor(0, 18);
              display.print(F("Deadzone:"));
              display.setCursor(78, 18);
              display.print(F("[Adjust]"));
              
              display.setCursor(0, 27);
              display.print(F("Deflt mode:"));
              display.setCursor(78, 27);
              display.print(findStringInIdStr(enum_StickMode, Sys.defaultStickMode));
              
              drawCursor(70, focusedItem * 9);
              
              changeFocusOnUpDown(3);
              toggleEditModeOnSelectClicked();
              
              if(focusedItem == 1 && isEditMode)
              {
                page = PAGE_AXIS_TYPE;
                isEditMode = false;
              }
              else if(focusedItem == 2 && isEditMode)
              {
                page = PAGE_ADJUST_DEADZONE;
                isEditMode = false;
              }
              else if(focusedItem == 3)
                Sys.defaultStickMode = incDec(Sys.defaultStickMode, 0, STICK_MODE_COUNT - 1, INCDEC_WRAP, INCDEC_SLOW);
              
              if(heldButton == KEY_SELECT)
              {
                initialised = false;
                changeToScreen(SCREEN_HARDWARE_MENU);
              }
            }
            break;
          
          case PAGE_AXIS_TYPE:
            {
              isCalibratingControls = true;
              
              display.setCursor(0, 9);
              display.print(F("Type of axis"));
              
              //scrollable list
              if(!viewInitialised)
              {
                focusedItem = 1;
                topItem = 1;
                viewInitialised = true;
              }
              
              for(uint8_t line = 0; line < 4 && line < numItems; line++)
              {
                uint8_t ypos = 18 + line * 9;
                uint8_t item = topItem + line;
                if(focusedItem == item)
                  drawCursor(22, ypos);
                
                display.setCursor(0, ypos);
                uint8_t idx = item - 1;
                getSrcName(textBuff, SRC_STICK_AXIS_FIRST + idx, sizeof(textBuff));
                display.print(textBuff);
                display.print(F(":"));
                
                display.setCursor(30, ypos);
                display.print(findStringInIdStr(enum_StickAxisType, Sys.StickAxis[idx].type));
              }
              
              //Draw scroll bar
              drawScrollBar(127, 9, numItems, topItem, 4, 44);
              
              //'next' or 'finish' button
              drawDottedHLine(0, 54, 128, BLACK, WHITE);
              if(!allAxesAbsent || lastScreen == SCREEN_HOME)
              {
                display.setCursor(90, 56);
                display.print(F("[Next]"));
                if(focusedItem == numItems + 1)
                  drawCursor(82, 56);
              }
              else
              {
                display.setCursor(78, 56);
                display.print(F("[Finish]"));
                if(focusedItem == numItems + 1)
                  drawCursor(70, 56);
              }
              
              //handle navigation
              changeFocusOnUpDown(numItems + 1); //+1 for button focus
              if(focusedItem < topItem)
                topItem = focusedItem;
              while(focusedItem >= topItem + 4 && focusedItem < numItems + 1)
                topItem++;
              toggleEditModeOnSelectClicked();
              
              //edit parameters
              uint8_t idx = focusedItem - 1;
              if(idx < numItems)
                Sys.StickAxis[idx].type = incDec(Sys.StickAxis[idx].type, 0, STICK_AXIS_TYPE_COUNT - 1, INCDEC_WRAP, INCDEC_SLOW);
              
              if(focusedItem == numItems + 1 && isEditMode)
              {
                isEditMode = false;
                focusedItem = 1;
                viewInitialised = false;
                if(allAxesAbsent)
                {
                  initialised = false;
                  isRequestingStickCalibration = false;
                  isCalibratingControls = false;
                  if(lastScreen == SCREEN_HOME)
                    changeToScreen(SCREEN_HOME);
                }
                else
                {
                  calibrateSticks(CALIBRATE_INIT);
                  page = PAGE_MOVE_STICKS;
                }
              }
            }
            break;
            
          case PAGE_MOVE_STICKS:
            {
              if(hasSelfCenteringAxes)
                printFullScreenMessage(PSTR("Move all stick axes\nfully, then center\nthem. Proceed\nwhen done."));
              else
                printFullScreenMessage(PSTR("Move all stick axes\nfully. Proceed\nwhen done."));
                
              calibrateSticks(CALIBRATE_MOVE);

              //'next' or 'finish' button
              drawDottedHLine(0, 54, 128, BLACK, WHITE);
              if(hasSelfCenteringAxes || lastScreen == SCREEN_HOME)
              {
                display.setCursor(90, 56);
                display.print(F("[Next]"));
                drawCursor(82, 56);
              }
              else
              {
                display.setCursor(78, 56);
                display.print(F("[Finish]"));
                drawCursor(70, 56);
              }
              
              if(clickedButton == KEY_SELECT)
              {
                //add dead band to stick extremes
                calibrateSticks(CALIBRATE_DEADBAND); 
                isCalibratingControls = false;
                
                if(hasSelfCenteringAxes)
                  page = PAGE_ADJUST_DEADZONE;
                else
                {
                  initialised = false;
                  isRequestingStickCalibration = false;
                  if(lastScreen == SCREEN_HOME)
                    changeToScreen(SCREEN_HOME);
                }
              }
            }
            break;
            
          case PAGE_ADJUST_DEADZONE:
            {
              display.setCursor(0, 9);
              display.print(F("Adjust deadzone"));
              
              //scrollable list

              if(!viewInitialised)
              {
                focusedItem = 1;
                topItem = 1;
                viewInitialised = true;
              }
              
              for(uint8_t line = 0; line < 4 && line < numItems; line++)
              {
                uint8_t ypos = 18 + line * 9;
                uint8_t item = topItem + line;
                if(focusedItem == item)
                  drawCursor(22, ypos);
                
                uint8_t idx = item - 1;

                display.setCursor(0, ypos);
                getSrcName(textBuff, SRC_STICK_AXIS_FIRST + idx, sizeof(textBuff));
                display.print(textBuff);
                display.print(F(":"));
                
                display.setCursor(30, ypos);
                if(Sys.StickAxis[idx].type == STICK_AXIS_SELF_CENTERING)
                {
                  display.print(Sys.StickAxis[idx].deadzone);
                  display.print(F("%"));
                }
                else
                  display.print(F("N/A"));
                
                display.setCursor(66, ypos);
                display.print(F("("));
                display.print(stickAxisIn[idx]/5);
                display.print(F(")"));
              }
              
              //Draw scroll bar
              drawScrollBar(127, 9, numItems, topItem, 4, 44);
              
              //'next' or 'finish' button
              drawDottedHLine(0, 54, 128, BLACK, WHITE);
              if(lastScreen == SCREEN_HOME)
              {
                display.setCursor(90, 56);
                display.print(F("[Next]"));
                if(focusedItem == numItems + 1)
                  drawCursor(82, 56);
              }
              else 
              {
                display.setCursor(78, 56);
                display.print(F("[Finish]"));
                if(focusedItem == numItems + 1)
                  drawCursor(70, 56);
              }
              
              //handle navigation
              changeFocusOnUpDown(numItems + 1); //+1 for button focus
              if(focusedItem < topItem)
                topItem = focusedItem;
              while(focusedItem >= topItem + 4 && focusedItem < numItems + 1)
                topItem++;
              toggleEditModeOnSelectClicked();
              
              //edit parameters
              uint8_t idx = focusedItem - 1;
              if(idx < numItems && Sys.StickAxis[idx].type == STICK_AXIS_SELF_CENTERING)
                Sys.StickAxis[idx].deadzone = incDec(Sys.StickAxis[idx].deadzone, 0, 15, INCDEC_NOWRAP, INCDEC_SLOW);
              
              if(focusedItem == numItems + 1 && isEditMode)
              {
                //exit calibration
                viewInitialised = false;
                isRequestingStickCalibration = false;
                initialised = false;
                if(lastScreen == SCREEN_HOME)
                  changeToScreen(SCREEN_HOME);
              }
            }
            break;
        }
      }
      break;
      
    case SCREEN_KNOBS:
      {
        drawHeader(hardwareMenu[HARDWARE_MENU_KNOBS]);

        enum {
          PAGE_START,
          PAGE_KNOB_TYPE,
          PAGE_MOVE_KNOBS, 
          PAGE_ADJUST_DEADZONE
        };
        
        static uint8_t page = PAGE_START;
        static bool initialised = false;

        if(!initialised)
        {
          initialised = true;
          focusedItem = 1;
          isEditMode = false;
          page = (lastScreen == SCREEN_HOME) ? PAGE_KNOB_TYPE : PAGE_START;
        }

        uint8_t numItems = NUM_KNOBS;
        
        bool allKnobsAbsent = false;
        bool hasCenterDetentKnobs = false;
        uint8_t cntrQQ = 0;
        for(uint8_t i = 0; i < NUM_KNOBS; i++)
        {
          if(Sys.Knob[i].type == KNOB_ABSENT)
            cntrQQ++;
          else if(Sys.Knob[i].type == KNOB_CENTER_DETENT)
            hasCenterDetentKnobs = true;
        }
        if(cntrQQ == NUM_KNOBS)
          allKnobsAbsent = true;

        static uint8_t topItem;
        static bool viewInitialised = false;

        switch(page)
        {
          case PAGE_START:
            {
              display.setCursor(0, 9);
              display.print(F("Calibrtn:"));
              display.setCursor(78, 9);
              display.print(F("[Start]"));
              
              display.setCursor(0, 18);
              display.print(F("Deadzone:"));
              display.setCursor(78, 18);
              display.print(F("[Adjust]"));
              
              drawCursor(70, focusedItem * 9);
              
              changeFocusOnUpDown(2);
              toggleEditModeOnSelectClicked();
              
              if(focusedItem == 1 && isEditMode)
              {
                page = PAGE_KNOB_TYPE;
                isEditMode = false;
              }
              else if(focusedItem == 2 && isEditMode)
              {
                page = PAGE_ADJUST_DEADZONE;
                isEditMode = false;
              }
              
              if(heldButton == KEY_SELECT)
              {
                initialised = false;
                changeToScreen(SCREEN_HARDWARE_MENU);
              }
            }
            break;
                    
          case PAGE_KNOB_TYPE:
            {
              isCalibratingControls = true;
              
              display.setCursor(0, 9);
              display.print(F("Type of knob"));
              
              //scrollable list
              
              if(!viewInitialised)
              {
                focusedItem = 1;
                topItem = 1;
                viewInitialised = true;
              }
              
              for(uint8_t line = 0; line < 4 && line < numItems; line++)
              {
                uint8_t ypos = 18 + line * 9;
                uint8_t item = topItem + line;
                if(focusedItem == item)
                  drawCursor(40, ypos);
                
                display.setCursor(0, ypos);
                uint8_t idx = item - 1;
                getSrcName(textBuff, SRC_KNOB_FIRST + idx, sizeof(textBuff));
                display.print(textBuff);
                display.print(F(":"));
                
                display.setCursor(48, ypos);
                display.print(findStringInIdStr(enum_KnobType, Sys.Knob[idx].type));
              }
              
              //Draw scroll bar
              drawScrollBar(127, 9, numItems, topItem, 4, 44);
              
              //'next' or 'finish' button
              drawDottedHLine(0, 54, 128, BLACK, WHITE);
              if(!allKnobsAbsent || lastScreen == SCREEN_HOME)
              {
                display.setCursor(90, 56);
                display.print(F("[Next]"));
                if(focusedItem == numItems + 1)
                  drawCursor(82, 56);
              }
              else
              {
                display.setCursor(78, 56);
                display.print(F("[Finish]"));
                if(focusedItem == numItems + 1)
                  drawCursor(70, 56);
              }
              
              //handle navigation
              changeFocusOnUpDown(numItems + 1); //+1 for button focus
              if(focusedItem < topItem)
                topItem = focusedItem;
              while(focusedItem >= topItem + 4 && focusedItem < numItems + 1)
                topItem++;
              toggleEditModeOnSelectClicked();
              
              //edit parameters
              uint8_t idx = focusedItem - 1;
              if(idx < numItems)
                Sys.Knob[idx].type = incDec(Sys.Knob[idx].type, 0, KNOB_TYPE_COUNT - 1, INCDEC_WRAP, INCDEC_SLOW);
              
              if(focusedItem == numItems + 1 && isEditMode)
              {
                isEditMode = false;
                focusedItem = 1;
                viewInitialised = false;
                if(allKnobsAbsent)
                {
                  initialised = false;
                  isRequestingKnobCalibration = false;
                  isCalibratingControls = false;
                  if(lastScreen == SCREEN_HOME)
                    changeToScreen(SCREEN_HOME);
                }
                else
                {
                  calibrateKnobs(CALIBRATE_INIT);
                  page = PAGE_MOVE_KNOBS;
                }
              }
            }
            break;
            
          case PAGE_MOVE_KNOBS:
            {
              if(hasCenterDetentKnobs)
                printFullScreenMessage(PSTR("Move all knobs\nfully, then center\nthem. Proceed\nwhen done."));
              else
                printFullScreenMessage(PSTR("Move all knobs\nfully. Proceed\nwhen done."));
              
              calibrateKnobs(CALIBRATE_MOVE);
              
              //'next' or 'finish' button
              drawDottedHLine(0, 54, 128, BLACK, WHITE);
              if(hasCenterDetentKnobs || lastScreen == SCREEN_HOME)
              {
                display.setCursor(90, 56);
                display.print(F("[Next]"));
                drawCursor(82, 56);
              }
              else
              {
                display.setCursor(78, 56);
                display.print(F("[Finish]"));
                drawCursor(70, 56);
              }
              
              if(clickedButton == KEY_SELECT)
              {
                //add dead band to extremes
                calibrateKnobs(CALIBRATE_DEADBAND); 
                isCalibratingControls = false;
                
                if(hasCenterDetentKnobs)
                  page = PAGE_ADJUST_DEADZONE;
                else
                {
                  initialised = false;
                  isRequestingKnobCalibration = false;
                  if(lastScreen == SCREEN_HOME)
                    changeToScreen(SCREEN_HOME);
                }
              }
            }
            break;
            
          case PAGE_ADJUST_DEADZONE:
            {
              display.setCursor(0, 9);
              display.print(F("Adjust deadzone"));
              
              //scrollable list

              if(!viewInitialised)
              {
                focusedItem = 1;
                topItem = 1;
                viewInitialised = true;
              }
              
              for(uint8_t line = 0; line < 4 && line < numItems; line++)
              {
                uint8_t ypos = 18 + line * 9;
                uint8_t item = topItem + line;
                if(focusedItem == item)
                  drawCursor(40, ypos);
                
                uint8_t idx = item - 1;

                display.setCursor(0, ypos);
                getSrcName(textBuff, SRC_KNOB_FIRST + idx, sizeof(textBuff));
                display.print(textBuff);
                display.print(F(":"));
                
                display.setCursor(48, ypos);
                if(Sys.Knob[idx].type == KNOB_CENTER_DETENT)
                {
                  display.print(Sys.Knob[idx].deadzone);
                  display.print(F("%"));
                }
                else
                  display.print(F("N/A"));
                
                display.setCursor(84, ypos);
                display.print(F("("));
                display.print(knobIn[idx]/5);
                display.print(F(")"));
              }
              
              //Draw scroll bar
              drawScrollBar(127, 9, numItems, topItem, 4, 44);
              
              //'next' or 'finish' button
              drawDottedHLine(0, 54, 128, BLACK, WHITE);
              if(lastScreen == SCREEN_HOME)
              {
                display.setCursor(90, 56);
                display.print(F("[Next]"));
                if(focusedItem == numItems + 1)
                  drawCursor(82, 56);
              }
              else 
              {
                display.setCursor(78, 56);
                display.print(F("[Finish]"));
                if(focusedItem == numItems + 1)
                  drawCursor(70, 56);
              }
              
              //handle navigation
              changeFocusOnUpDown(numItems + 1); //+1 for button focus
              if(focusedItem < topItem)
                topItem = focusedItem;
              while(focusedItem >= topItem + 4 && focusedItem < numItems + 1)
                topItem++;
              toggleEditModeOnSelectClicked();
              
              //edit parameters
              uint8_t idx = focusedItem - 1;
              if(idx < numItems && Sys.Knob[idx].type == KNOB_CENTER_DETENT)
                Sys.Knob[idx].deadzone = incDec(Sys.Knob[idx].deadzone, 0, 15, INCDEC_NOWRAP, INCDEC_SLOW);
              
              if(focusedItem == numItems + 1 && isEditMode)
              {
                //exit calibration
                if(lastScreen == SCREEN_HOME)
                  changeToScreen(SCREEN_HOME);
                viewInitialised = false;
                isRequestingKnobCalibration = false;
                initialised = false;
              }
            }
            break;
        }
      }
      break;
      
    case SCREEN_SWITCHES:
      {
        drawHeader(hardwareMenu[HARDWARE_MENU_SWITCHES]);

        //-- Scrollable list

        bool hasNextButton = false;
        if(lastScreen == SCREEN_HOME)
          hasNextButton = true;

        //handle navigation
        changeFocusOnUpDown(hasNextButton ? NUM_PHYSICAL_SWITCHES + 1 : NUM_PHYSICAL_SWITCHES);
        uint8_t end = hasNextButton ? 5 : 6;
        static uint8_t topItem = 1;
        if(focusedItem < topItem)
          topItem = focusedItem;
        while(focusedItem >= topItem + end && focusedItem < NUM_PHYSICAL_SWITCHES + 1)
          topItem++;
        toggleEditModeOnSelectClicked();

        //fill list
        for(uint8_t line = 0; line < end && line < NUM_PHYSICAL_SWITCHES; line++)
        {
          uint8_t ypos = 9 + line * 9;
          if(focusedItem == topItem + line)
            drawCursor(28, ypos);
          display.setCursor(0, ypos);
          uint8_t idx = line + topItem - 1;
          getSrcName(textBuff, SRC_SW_PHYSICAL_FIRST + idx, sizeof(textBuff));
          display.print(textBuff);
          display.print(F(":"));
          display.setCursor(36, ypos);
          display.print(findStringInIdStr(enum_SwitchType, Sys.swType[idx]));
        }

        //scroll bar
        drawScrollBar(127, 9, NUM_PHYSICAL_SWITCHES, topItem, end, hasNextButton ? 44 : 54);

        //edit items
        uint8_t idx = focusedItem - 1;
        if(idx < NUM_PHYSICAL_SWITCHES)
          Sys.swType[idx] = incDec(Sys.swType[idx], 0, SW_TYPE_COUNT - 1, INCDEC_WRAP, INCDEC_SLOW);
        
        //show the 'next' button
        if(hasNextButton)
        {
          drawDottedHLine(0, 54, 128, BLACK, WHITE);
          display.setCursor(90, 56);
          display.print(F("[Next]"));
          if(focusedItem == NUM_PHYSICAL_SWITCHES + 1)
            drawCursor(82, 56);
        }

        //exit
        if((heldButton == KEY_SELECT && !hasNextButton)
           || (focusedItem == NUM_PHYSICAL_SWITCHES + 1 && clickedButton == KEY_SELECT))
        {
          changeToScreen(lastScreen);
          isRequestingSwitchesSetup = false;
        }
      }
      break;
    
    case SCREEN_BATTERY:
      {
        drawHeader(hardwareMenu[HARDWARE_MENU_BATTERY]);
        
        bool hasNextButton = false;
        if(lastScreen == SCREEN_HOME)
          hasNextButton = true;

        display.setCursor(0, 9);
        display.print(F("Gauge min:"));
        display.setCursor(72, 9);
        printVoltage(Sys.batteryVoltsMin);

        display.setCursor(0, 18);
        display.print(F("Gauge max:"));
        display.setCursor(72, 18);
        printVoltage(Sys.batteryVoltsMax);
        
        display.setCursor(0, 27);
        display.print(F("Multplr:"));
        display.setCursor(72, 27);
        display.print(Sys.batteryCalibrationFactor);
        
        display.setCursor(0, hasNextButton ? 45 : 56);
        display.print(F("("));
        printVoltage(batteryVoltsNow);
        display.print(F(")"));
        
        if(hasNextButton)
        {
          drawDottedHLine(0, 54, 128, BLACK, WHITE);
          display.setCursor(90, 56);
          display.print(F("[Next]"));
          if(focusedItem == 4)
            drawCursor(82, 56);
        }
        
        if(focusedItem < 4)
          drawCursor(64, focusedItem * 9);
        
        changeFocusOnUpDown(hasNextButton ? 4 : 3);
        toggleEditModeOnSelectClicked();
        
        //edit items
        if(focusedItem == 1)
        {
          //scale down by 1/10 since we display only 2 decimals
          int16_t val = Sys.batteryVoltsMin / 10;
          int16_t min = 300;
          int16_t max = (Sys.batteryVoltsMax - 100) / 10;
          //inc dec
          val = incDec(val, min, max, INCDEC_NOWRAP, INCDEC_NORMAL);
          //scale back
          Sys.batteryVoltsMin = val * 10;
        }
        else if(focusedItem == 2)
        {
          //scale down by 1/10 since we display only 2 decimals
          int16_t val = Sys.batteryVoltsMax / 10;
          int16_t min = (Sys.batteryVoltsMin + 100) / 10;
          int16_t max = 1500;
          //inc dec
          val = incDec(val, min, max, INCDEC_NOWRAP, INCDEC_NORMAL);
          //scale back
          Sys.batteryVoltsMax = val * 10;
        }
        else if(focusedItem == 3)
          Sys.batteryCalibrationFactor = incDec(Sys.batteryCalibrationFactor, 0, 2000, INCDEC_NOWRAP, INCDEC_NORMAL, INCDEC_FAST);

        //exit
        if((heldButton == KEY_SELECT && !hasNextButton) || (focusedItem == 4 && clickedButton == KEY_SELECT))
        {
          batteryGaugeCalibrated = true;
          changeToScreen(lastScreen);
        }
      }
      break;

    case SCREEN_UNLOCK_SECURITY:
      {
        validatePassword(SCREEN_SECURITY, SCREEN_SYSTEM_MENU);
      }
      break;
      
    case SCREEN_SECURITY:
      {
        if(isEditTextDialog)
        {
          editTextDialog(PSTR("Password"), Sys.password, sizeof(Sys.password), true, false, false);
          break;
        }

        drawHeader(systemMenu[SYSTEM_MENU_SECURITY]);
        
        drawCheckbox(8, 9, Sys.lockModels);
        display.setCursor(18, 9);
        display.print(F("Lock models"));

        drawCheckbox(8, 18, Sys.lockStartup);
        display.setCursor(18, 18);
        display.print(F("Lock startup"));

        drawCheckbox(8, 27, Sys.lockOnInactivity);
        display.setCursor(18, 27);
        display.print(F("Lock on inactvty"));
        
        display.setCursor(8, 36);
        if(isEmptyStr(Sys.password, sizeof(Sys.password)))
          display.print(F("[Set password]"));
        else
          display.print(F("[Change password]"));

        changeFocusOnUpDown(4);
        toggleEditModeOnSelectClicked();
        drawCursor(0, focusedItem * 9);
        
        if(focusedItem == 1)
          Sys.lockModels = incDec(Sys.lockModels, 0, 1, INCDEC_WRAP, INCDEC_PRESSED);
        else if(focusedItem == 2 && isEditMode)
        {
          Sys.lockStartup = incDec(Sys.lockStartup, 0, 1, INCDEC_WRAP, INCDEC_PRESSED);
          if(!Sys.lockStartup)
            Sys.lockOnInactivity = false;
        }
        else if(focusedItem == 3 && isEditMode)
        {
          Sys.lockOnInactivity = incDec(Sys.lockOnInactivity, 0, 1, INCDEC_WRAP, INCDEC_PRESSED);
          if(Sys.lockOnInactivity)
            Sys.lockStartup = true;
        }
        else if(focusedItem == 4 && isEditMode)
          isEditTextDialog = true;

        //exit
        if(heldButton == KEY_SELECT)
          changeToScreen(SCREEN_SYSTEM_MENU);
      }
      break;

    case SCREEN_UNLOCK_DEBUG:
      {
        validatePassword(SCREEN_DEBUG, SCREEN_SYSTEM_MENU);
      }
      break;
    
    case SCREEN_DEBUG:
      {
        drawHeader(systemMenu[SYSTEM_MENU_DEBUG]);
 
        enum {
          ITEM_VIEW_STATISTICS,
          ITEM_SHOW_CHARACTER_SET,
          ITEM_CONFIGURE_SCREENSHOTS,
          ITEM_SHOW_LOOP_TIME,
          ITEM_DISABLE_INTERLACING,
          ITEM_SIMULATE_TELEMETRY,
          ITEM_ADJUST_LONG_PRESS_DELAY,
          ITEM_ADJUST_KEY_REPEAT_INTERVAL,
          ITEM_ADJUST_FIXED_LOOP_TIME,
          ITEM_GRAPHICS_TEST,
          ITEM_DUMP_INTERNAL_EEPROM,
          ITEM_DUMP_EXTERNAL_EEPROM,
          ITEM_BACKUP_SYSTEM_SETTINGS,
          ITEM_RESTORE_SYSTEM_SETTINGS,
          ITEM_FACTORY_RESET,
          
          ITEM_COUNT
        };
        
        uint8_t listItemIDs[ITEM_COUNT]; 
        uint8_t listItemCount = 0;
        
        //add item Ids to the list of Ids
        for(uint8_t i = 0; i < sizeof(listItemIDs); i++)
        {
          if(i == ITEM_DUMP_EXTERNAL_EEPROM && !eeHasExternalEE())
            continue;
          listItemIDs[listItemCount++] = i;
        }
        
        //initialise
        static uint8_t topItem;
        static uint8_t lastFocusedItem;
        static bool viewInitialised = false;
        if(!viewInitialised)
        {
          focusedItem = 1;
          lastFocusedItem = 1;
          topItem = 1;
          viewInitialised = true;
        }
        
        //handle navigation
        focusedItem = lastFocusedItem;
        changeFocusOnUpDown(listItemCount);
        if(focusedItem < topItem)
          topItem = focusedItem;
        while(focusedItem >= topItem + 6)
          topItem++;
        lastFocusedItem = focusedItem;
        
        //fill list and edit items
        for(uint8_t line = 0; line < 6 && line < listItemCount; line++)
        {
          uint8_t ypos = 9 + line*9;
          if(focusedItem == topItem + line)
            drawCursor(0, ypos);
          
          if((topItem - 1 + line) >= listItemCount)
            break;
          
          uint8_t itemID = listItemIDs[topItem - 1 + line];
          bool isFocused = (itemID == listItemIDs[focusedItem - 1]);
          
          display.setCursor(8, ypos);
          switch(itemID)
          {
            case ITEM_VIEW_STATISTICS:
              {
                display.print(F("[View statistics]"));
                if(isFocused && clickedButton == KEY_SELECT)
                  changeToScreen(SCREEN_DEBUG_STATISTICS);
              }
              break;

            case ITEM_SHOW_LOOP_TIME:
              {
                drawCheckbox(display.getCursorX(), ypos, Sys.showLoopTime);
                display.setCursor(display.getCursorX() + 10, ypos);
                display.print(F("Show loop time"));
                if(isFocused)
                {
                  toggleEditModeOnSelectClicked();
                  Sys.showLoopTime = incDec(Sys.showLoopTime, 0, 1, INCDEC_WRAP, INCDEC_PRESSED);
                }
              }
              break;

            case ITEM_SIMULATE_TELEMETRY:
              {
                drawCheckbox(display.getCursorX(), ypos, Sys.simulateTelemetry);
                display.setCursor(display.getCursorX() + 10, ypos);
                display.print(F("Simulate telemetry"));
                if(isFocused)
                {
                  toggleEditModeOnSelectClicked();
                  bool lastState = Sys.simulateTelemetry;
                  Sys.simulateTelemetry = incDec(Sys.simulateTelemetry, 0, 1, INCDEC_WRAP, INCDEC_PRESSED);
                  if(!lastState && Sys.simulateTelemetry)
                    makeToast(PSTR("ID:0x30, Src:Virt1"), 2000, 300);
                }
              }
              break;
              
            case ITEM_DISABLE_INTERLACING:
              {
                drawCheckbox(display.getCursorX(), ypos, Sys.disableInterlacing);
                display.setCursor(display.getCursorX() + 10, ypos);
                display.print(F("No LCD interlacing"));
                if(isFocused)
                {
                  toggleEditModeOnSelectClicked();
                  bool lastState = Sys.disableInterlacing;
                  Sys.disableInterlacing = incDec(Sys.disableInterlacing, 0, 1, INCDEC_WRAP, INCDEC_PRESSED);
                  if(!lastState && Sys.disableInterlacing)
                    makeToast(PSTR("May reduce performnc"), 2000, 300);
                }
              }
              break;

            case ITEM_ADJUST_LONG_PRESS_DELAY: 
              {
                display.print(F("[Long press delay]")); 
                if(isFocused && clickedButton == KEY_SELECT)
                  changeToScreen(DIALOG_ADJUST_LONG_PRESS_DELAY);
              }
              break;

            case ITEM_ADJUST_KEY_REPEAT_INTERVAL: 
              {
                display.print(F("[Key repeat intrvl]")); 
                if(isFocused && clickedButton == KEY_SELECT)
                  changeToScreen(DIALOG_ADJUST_KEY_REPEAT_INTERVAL);
              }
              break;

            case ITEM_ADJUST_FIXED_LOOP_TIME: 
              {
                display.print(F("[Fixed loop time]")); 
                if(isFocused && clickedButton == KEY_SELECT)
                  changeToScreen(DIALOG_ADJUST_FIXED_LOOP_TIME);
              }
              break;
              
            case ITEM_GRAPHICS_TEST:
              {
                display.print(F("[Graphics test]")); 
                if(isFocused && clickedButton == KEY_SELECT)
                  changeToScreen(SCREEN_GRAPHICS_TEST);
              }
              break;
              
            case ITEM_DUMP_INTERNAL_EEPROM:
              {
                display.print(F("[Dump intnl EEPROM]")); 
                if(isFocused && clickedButton == KEY_SELECT)
                  changeToScreen(SCREEN_INTERNAL_EEPROM_DUMP);
              }
              break;
              
            case ITEM_DUMP_EXTERNAL_EEPROM: 
              {
                display.print(F("[Dump extnl EEPROM]")); 
                if(isFocused && clickedButton == KEY_SELECT)
                  changeToScreen(SCREEN_EXTERNAL_EEPROM_DUMP);
              }
              break;
              
            case ITEM_SHOW_CHARACTER_SET:
              {
                display.print(F("[View char set]")); 
                if(isFocused && clickedButton == KEY_SELECT)
                  changeToScreen(SCREEN_CHARACTER_SET);
              }
              break;
              
            case ITEM_CONFIGURE_SCREENSHOTS:
              {
                display.print(F("[Screenshot config]"));
                if(isFocused && clickedButton == KEY_SELECT)
                {
                  if(sdHasCard())
                    changeToScreen(SCREEN_SCREENSHOT_CONFIG);
                  else
                    makeToast(PSTR("SD card not found"), 2000, 0);
                }
              }
              break;

            case ITEM_BACKUP_SYSTEM_SETTINGS:
              {
                display.print(F("[Back up settings]")); 
                if(isFocused && clickedButton == KEY_SELECT)
                {
                  if(sdHasCard())
                    changeToScreen(CONFIRMATION_BACKUP_SYSTEM_SETTINGS);
                  else
                    makeToast(PSTR("SD card not found"), 2000, 0);
                }
              }
              break;

            case ITEM_RESTORE_SYSTEM_SETTINGS:
              {
                display.print(F("[Restore settings]")); 
                if(isFocused && clickedButton == KEY_SELECT)
                {
                  if(sdHasCard())
                    changeToScreen(CONFIRMATION_RESTORE_SYSTEM_SETTINGS);
                  else
                    makeToast(PSTR("SD card not found"), 2000, 0);
                }
              }
              break;
              
            case ITEM_FACTORY_RESET:
              {
                display.print(F("[Factory reset]")); 
                if(isFocused && clickedButton == KEY_SELECT)
                  changeToScreen(CONFIRMATION_FACTORY_RESET);
              }
              break;
          }
        }
        
        //Draw scroll bar
        drawScrollBar(127, 9, listItemCount, topItem, 6, 6 * 9);
        
        //exit
        if(heldButton == KEY_SELECT)
        {
          changeToScreen(SCREEN_SYSTEM_MENU);
          viewInitialised = false;
        }
      }
      break;

    case SCREEN_DEBUG_STATISTICS:
      {
        drawHeader(PSTR("Statistics"));

        telemetryForceRequest = true;

        enum {
          ITEM_PACKET_RATE,
          ITEM_UP_TIME,
          ITEM_LOOP_NUM,
          ITEM_INACTIVITY_TIME,
          ITEM_FREE_RAM,
          ITEM_TX_RX_ID,
          
          ITEM_COUNT
        };

        //initialise
        static uint8_t thisPage = 1;

        //handle navigation
        uint8_t numPages = (ITEM_COUNT + 5) / 6;
        isEditMode = true;
        thisPage = incDec(thisPage, numPages, 1, INCDEC_WRAP, INCDEC_SLOW);

        //fill list
        for(uint8_t line = 0; line < 6 && line < ITEM_COUNT; line++)
        {
          uint8_t ypos = 9 + line * 9;
          uint8_t itemID = (thisPage - 1) * 6 + line;
          if(itemID >= ITEM_COUNT)
            break;

          display.setCursor(0, ypos);
          switch(itemID)
          {
            case ITEM_PACKET_RATE:
              {
                display.print(F("Pkt rate:"));
                display.setCursor(66, ypos);
                display.print(RFLinkStatistics.transmitterPacketRate);
                display.print(F(", "));
                display.print(RFLinkStatistics.receiverPacketRate);
              }
              break;
            
            case ITEM_UP_TIME:
              {
                display.print(F("Up time:"));
                display.setCursor(66, ypos);
                printHHMMSS(millis());
              }
              break;
            
            case ITEM_INACTIVITY_TIME:
              {
                display.print(F("Inactvty:"));
                display.setCursor(66, ypos);
                printHHMMSS(millis() - inputsLastMovedTime);
              }
              break;
            
            case ITEM_FREE_RAM:
              {
                display.print(F("Free RAM:"));
                display.setCursor(66, ypos);
                display.print(getFreeRam());
                display.setCursor(display.getCursorX() + 3, ypos);
                display.print(F("bytes"));
              }
              break;
            
            case ITEM_LOOP_NUM:
              {
                display.print(F("Loop #:"));
                display.setCursor(66, ypos);
                display.print(thisLoopNum);
              }
              break;

            case ITEM_TX_RX_ID:
              {
                display.print(F("TX, RX ID:"));
                display.setCursor(66, ypos);
                if(RFLinkStatistics.transmitterID == 0)
                  display.print(F("No data"));
                else
                {
                  display.print(F("0x"));
                  if(RFLinkStatistics.transmitterID < 16)
                    display.print(F("0"));
                  display.print(RFLinkStatistics.transmitterID, HEX);
                  display.print(F(", 0x"));
                  if(RFLinkStatistics.receiverID < 16)
                    display.print(F("0"));
                  display.print(RFLinkStatistics.receiverID, HEX);
                }
              }
              break;
          }
        }

        //Draw scroll bar
        drawScrollBar(127, 9, numPages, thisPage, 1, 1 * 54);

        //exit
        if(heldButton == KEY_SELECT)
        {
          changeToScreen(SCREEN_DEBUG);
          telemetryForceRequest = false;
          thisPage = 1;
        }
      }
      break;
      
    case SCREEN_INTERNAL_EEPROM_DUMP:
    case SCREEN_EXTERNAL_EEPROM_DUMP:
      {
        //We read 32 bytes at a time and cache them, only updating when the view gets scrolled.
        int16_t numPages = eeInternalEEGetSize() / 32;
        if(theScreen == SCREEN_EXTERNAL_EEPROM_DUMP)
          numPages = eeExternalEEGetSize() / 32;
        
        static int16_t page = 0; 
        
        static bool viewInitialised = false;
        static bool needsUpdate = true;
        if(!viewInitialised)
        {
          viewInitialised = true;
          needsUpdate = true;
          page = 0;
          //save data first at once, as there could be pending writes
          showWaitMessage();
          stopTones();
          eeSaveModelData(Sys.activeModelIdx);
          eeSaveSysConfig();
        }
        
        //handle navigation
        int16_t lastPage = page;
        isEditMode = true;
        page = incDec(page, numPages - 1, 0, INCDEC_WRAP, INCDEC_SLOW, INCDEC_NORMAL);
        if(page != lastPage)
          needsUpdate = true;
        
        //fill buffer
        if(needsUpdate)
        {
          needsUpdate = false;
          for(uint8_t idx = 0; idx < 32 && idx < sizeof(textBuff); idx++)
          {
            uint32_t addr = ((int32_t)page * 32) + idx;
            if(theScreen == SCREEN_EXTERNAL_EEPROM_DUMP)
              textBuff[idx] = eeExternalEEReadByte(addr);
            else
              textBuff[idx] = eeInternalEEReadByte(addr);
          }
        }

        //--- draw
        
        display.drawVLine(32, 0, 64, BLACK);
        display.drawVLine(95, 0, 64, BLACK);
        
        for(uint8_t line = 0; line < 8; line++)
        {
          //--- show offsets in decimal
          display.setCursor(0, line*8);
          //count the digits of the address
          uint8_t digits = 1;
          uint32_t addr = ((int32_t)page * 32) + line * 4; //4 bytes per line
          uint32_t num = addr;          
          while(num >= 10)
          {
            num /= 10;
            digits++;
          }
          //print leading zeros
          while(digits < 5)
          {
            display.print(F("0"));
            digits++;
          }
          //print
          display.print(addr); 
          
          //--- show bytes
          for(uint8_t col = 0; col < 4; col++)
          {
            display.setCursor(36 + col * 15, line * 8);
            uint8_t idx = (line * 4) + col;
            uint8_t val = textBuff[idx];
            if(val < 0x10)
              display.print(F("0"));
            display.print(val, 16); //print as hex
            
            //show the characters
            display.setCursor(99 + col * 6, line * 8);
            if(val == 0x00 || val == 0x20 || val == 0xFF || (val >= 0x0A && val <= 0x0D))
              display.write(0x2E);
            else
              display.write(val);
          }
        }
        
        //scrollbar
        drawScrollBar(127, 0, numPages, page + 1, 1, 1 * 64);
        
        //Exit
        if(heldButton == KEY_SELECT)
        {
          viewInitialised = false;
          changeToScreen(SCREEN_DEBUG);
        }
      }
      break;
      
    case SCREEN_CHARACTER_SET:
      {
        display.drawVLine(9, 0, 64, BLACK);
        display.drawHLine(0, 9, 128, BLACK);
        //show horizontal markers
        for(uint8_t i = 0; i < 16; i++)
        {
          display.setCursor(12 + i*7, 1);
          display.print(i, 16); //as hex
        }
        
        const uint8_t itemsPerPage = 16 * 6;
        const uint8_t numPages = 3;
        static uint8_t thisPage = 1;
        isEditMode = true;
        thisPage = incDec(thisPage, numPages, 1, INCDEC_WRAP, INCDEC_SLOW);
        
        uint16_t startIdx = (thisPage - 1) * itemsPerPage;
        for(uint16_t i = startIdx; i < startIdx + itemsPerPage && i < 256; i++)
        {
          uint8_t xOffset = 7 * ((i - startIdx) % 16);
          uint8_t yOffset = 9 * ((i - startIdx) / 16);
          display.setCursor(12 + xOffset, 11 + yOffset);
          display.write(i);
          //show vertical markers
          if(xOffset == 0)
          {
            display.setCursor(2, 11 + yOffset);
            display.print(i/16, 16); //as hex
          }
        }
        
        //show scrollbar
        drawScrollBar(127, 11, numPages, thisPage, 1, 1 * 53);
        
        //Exit
        if(heldButton == KEY_SELECT)
        {
          thisPage = 1;
          changeToScreen(SCREEN_DEBUG);
        }
      }
      break;
      
    case SCREEN_SCREENSHOT_CONFIG:
      {
        drawHeader(PSTR("Screenshot config"));
        
        //use a temporary variable for the swtch and assign later 
        //to avoid unintended action while scrolling through the options
        static uint8_t tempSwtch;
        static bool tempInitialised = false;
        if(!tempInitialised)
        {
          tempSwtch = screenshotSwtch;
          tempInitialised = true;
        }
        
        display.setCursor(0, 9);
        display.print(F("Switch:"));
        display.setCursor(66, 9);
        getControlSwitchName(textBuff, tempSwtch, sizeof(textBuff));
        display.print(textBuff);
        
        display.setCursor(0, 46);
        display.print(F("(These settings are\ntemporary.)"));
        
        drawCursor(58, focusedItem * 9);
        
        changeFocusOnUpDown(1);
        toggleEditModeOnSelectClicked();
        
        if(focusedItem == 1)
          tempSwtch = incDecControlSwitch(tempSwtch, INCDEC_FLAG_PHY_SW | INCDEC_FLAG_TRIM_AS_SW);
        
        //assign from temp
        if(!isEditMode || (buttonCode == 0 && millis() - buttonReleaseTime >= 1000))
        {
          screenshotSwtch = tempSwtch;
          tempInitialised = false;
        }
          
        if(heldButton == KEY_SELECT)
        {
          changeToScreen(SCREEN_DEBUG);
          //assign from temp
          screenshotSwtch = tempSwtch;
          tempInitialised = false;
        }
      }
      break;

    case DIALOG_ADJUST_LONG_PRESS_DELAY:
      {
        drawBoundingBox(11, 14, 105, 35,BLACK);
        display.setCursor(17, 18);
        display.print(F("Long press delay"));
        display.setCursor(47, 28);
        display.print(Sys.longPressDelay);
        display.setCursor(display.getCursorX() + 3, 28);
        display.print(F("ms"));
        drawCursor(39, 28);

        isEditMode = true;
        Sys.longPressDelay = incDec(Sys.longPressDelay, LONG_PRESS_DELAY_MIN, LONG_PRESS_DELAY_MAX, INCDEC_NOWRAP, INCDEC_NORMAL);

        if(clickedButton == KEY_SELECT || heldButton == KEY_SELECT)
          changeToScreen(SCREEN_DEBUG);
      }
      break;

    case DIALOG_ADJUST_KEY_REPEAT_INTERVAL:
      {
        drawBoundingBox(2, 14, 124, 35,BLACK);
        display.setCursor(7, 18);
        display.print(F("Key repeat interval"));
        display.setCursor(47, 28);
        display.print(Sys.keyRepeatInterval);
        display.setCursor(display.getCursorX() + 3, 28);
        display.print(F("ms"));
        drawCursor(39, 28);

        isEditMode = true;
        Sys.keyRepeatInterval = incDec(Sys.keyRepeatInterval, KEY_REPEAT_INTERVAL_MIN, KEY_REPEAT_INTERVAL_MAX, INCDEC_NOWRAP, INCDEC_NORMAL);

        if(clickedButton == KEY_SELECT || heldButton == KEY_SELECT)
          changeToScreen(SCREEN_DEBUG);
      }
      break;

    case DIALOG_ADJUST_FIXED_LOOP_TIME:
      {
        static uint8_t tempVal;
        static bool tempInitialised = false;
        if(!tempInitialised)
        {
          tempInitialised = true;
          tempVal = Sys.fixedLoopTime;
        }

        drawBoundingBox(2, 14, 124, 35,BLACK);
        display.setCursor(7, 18);
        display.print(F("Fixed loop time"));
        display.setCursor(47, 28);
        display.print(tempVal);
        display.setCursor(display.getCursorX() + 3, 28);
        display.print(F("ms"));
        drawCursor(39, 28);

        isEditMode = true;
        tempVal = incDec(tempVal, FIXED_LOOP_TIME_MIN, FIXED_LOOP_TIME_MAX, INCDEC_NOWRAP, INCDEC_SLOW);

        if(buttonCode == 0 && millis() - buttonReleaseTime >= 500)
          Sys.fixedLoopTime = tempVal; //assign from temp
          
        if(clickedButton == KEY_SELECT || heldButton == KEY_SELECT)
        {
          changeToScreen(SCREEN_DEBUG);
          tempInitialised = false;
          Sys.fixedLoopTime = tempVal; //assign from temp
        }
      }
      break;

    case CONFIRMATION_BACKUP_SYSTEM_SETTINGS:
      {
        static bool initialised = false;
        static bool fileExists = false;
        if(!initialised)
        {
          fileExists = sdSystemSettingsExists();
          initialised = true;
        }
        if(fileExists)
          printFullScreenMessage(PSTR("The backup file\nalready exists.\nOverwrite it?\n\nYes [Up] \nNo [Down]"));
        if(clickedButton == KEY_UP || !fileExists)
        {
          showWaitMessage();
          stopTones();
          if(!sdBackupSystemSettings())
            makeToast(PSTR("Back up failed"), 2000, 0);
          initialised = false;
          changeToScreen(SCREEN_DEBUG);
        }
        else if(clickedButton == KEY_DOWN || heldButton == KEY_SELECT)
        {
          initialised = false;
          changeToScreen(SCREEN_DEBUG);
        }
      }
      break;

    case CONFIRMATION_RESTORE_SYSTEM_SETTINGS:
      {
        if(lastScreen == SCREEN_HOME)
          printFullScreenMessage(PSTR("Restore system\nsettings from\nthe backup file?\n\nYes [Up] \nNo [Down]"));
        else
          printFullScreenMessage(PSTR("System settings will\nbe overwritten.\nContinue?\n\nYes [Up] \nNo [Down]"));
        if(clickedButton == KEY_UP)
        {
          showWaitMessage();
          stopTones();
          eeSaveSysConfig(); //save first to EEPROM to be able to revert changes
          if(sdRestoreSystemSettings())
          {
            //reset flags coming from initial setup
            isRequestingSettingsRestore = false;
            isRequestingStickCalibration = false;
            isRequestingKnobCalibration = false;
            isRequestingSwitchesSetup = false;
            batteryGaugeCalibrated = true;

            //save to EEPROM
            eeSaveSysConfig();

            //show message if errors were encountered in the imported data
            if(dbgTotalErrorLines > 0)
              handleDataImportWarningUI();
          }
          else
          {
            eeReadSysConfig(); //revert changes
            if(!sdSystemSettingsExists())
              makeToast(PSTR("File not found"), 2000, 0);
            else
              makeToast(PSTR("Restore failed"), 2000, 0);
          }
          isRequestingSettingsRestore = false;
          changeToScreen(lastScreen);
        }
        else if(clickedButton == KEY_DOWN || heldButton == KEY_SELECT)
        {
          isRequestingSettingsRestore = false;
          changeToScreen(lastScreen);
        }
      }
      break;
      
    case CONFIRMATION_FACTORY_RESET:
      {
        printFullScreenMessage(PSTR("Factory reset will\nerase all data,\nincluding models."
                                "\nPress [UP]\nrepeatedly\nto confirm."));
        //trigger action
        static uint8_t cntr = 0;
        if(pressedButton == KEY_UP)
          cntr++;
        if(cntr >= 5)
        {
          stopTones();
          eeFactoryReset(); //implicitly calls the function that shows the progress
          while(1) //blocking
          {
            delay(10);
            readSwitchesAndButtons();
            determineButtonEvent();
            handlePowerOff();
            checkBattery();
            handleBatteryWarningUI();
            if(isDisplayingBatteryWarning)
              continue;
            inactivityAlarmHandler();
            playTones();
            display.clearDisplay();
            printFullScreenMessage(PSTR("All data has\nbeen erased.\nReboot to continue"));
            display.display();
          }
        }

        if(millis() - buttonStartTime > 500)
          cntr = 0;
        
        //show a graphical progress bar
        uint8_t w = ((uint16_t) 128 * cntr) / 5;
        display.fillRect(0, 61, w, 3, BLACK);

        if(heldButton == KEY_SELECT)
        {
          cntr = 0;
          changeToScreen(SCREEN_DEBUG);
        }
      } 
      break;
      
    case SCREEN_GRAPHICS_TEST:
      {
        display.setInterlace(false);

        enum {
          TEST_TEXT,
          TEST_PIXEL,
          TEST_H_LINE,
          TEST_V_LINE,
          TEST_LINE,
          TEST_RECTANGLE,
          TEST_FILLED_RECTANGLE,
          TEST_ROUND_RECTANGLE,
          TEST_FILLED_ROUND_RECTANGLE,
          TEST_CIRCLE,
          TEST_FILLED_CIRCLE,
          TEST_BITMAP,

          TEST_COUNT
        };

        static char const itemStr[TEST_COUNT][15] PROGMEM = {
          "Text",
          "Pixel",
          "HLine",
          "VLine",
          "Line",
          "Rect",
          "FillRect",
          "RoundRect",
          "FillRoundRect",
          "Circle",
          "FillCircle",
          "Bitmap",
        };

        //Dynamically allocated memory
        
        static struct TestData {
          uint8_t testId;
          uint8_t x0;
          uint8_t y0;
          uint8_t x1;
          uint8_t y1;
          uint8_t w;
          uint8_t h;
          uint8_t r;
        } *td = NULL;

        //Allocate memory if it hasn't been allocated yet
        
        if(td == NULL)
        {
          td = (struct TestData *)malloc(sizeof(struct TestData));
          if(td == NULL) //allocation failed
          {
            showMessage(PSTR("Failed to allocate\nmemory"));
            delay(2000);
            //force exit
            changeToScreen(SCREEN_DEBUG);
            break;
          }
          else
          {
            memset(td, 0, sizeof(*td));
            td->x1 = 15;
            td->y1 = 15;
            td->w = 16;
            td->h = 16;
            td->r = 4;
          }
        }

        //Run the tests
        
        bool hasX1 = false;
        bool hasY1 = false;
        bool hasWidth = false;
        bool hasHeight = false;
        bool hasRadius = false;

        switch(td->testId)
        {
          case TEST_TEXT:
            display.setCursor(td->x0, td->y0);
            display.print(F("Lorem ipsum dolor sit amet"));
            break;
            
          case TEST_PIXEL:
            display.drawPixel(td->x0, td->y0, BLACK);
            break;
          
          case TEST_LINE:
            display.drawLine(td->x0, td->y0, td->x1, td->y1, BLACK);
            hasX1 = true;
            hasY1 = true;
            break;

          case TEST_V_LINE:
            display.drawVLine(td->x0, td->y0, td->h, BLACK);
            hasHeight = true;
            break;
          
          case TEST_H_LINE:
            display.drawHLine(td->x0, td->y0, td->w, BLACK);
            hasWidth = true;
            break;
          
          case TEST_RECTANGLE:
            display.drawRect(td->x0, td->y0, td->w, td->h, BLACK);
            hasWidth = true;
            hasHeight = true;
            break;

          case TEST_FILLED_RECTANGLE:
            display.fillRect(td->x0, td->y0, td->w, td->h, BLACK);
            hasWidth = true;
            hasHeight = true;
            break;
          
          case TEST_ROUND_RECTANGLE:
            display.drawRoundRect(td->x0, td->y0, td->w, td->h, td->r,BLACK);
            hasWidth = true;
            hasHeight = true;
            hasRadius = true;
            break;

          case TEST_FILLED_ROUND_RECTANGLE:
            display.fillRoundRect(td->x0, td->y0, td->w, td->h, td->r,BLACK);
            hasWidth = true;
            hasHeight = true;
            hasRadius = true;
            break;
          
          case TEST_CIRCLE:
            display.drawCircle(td->x0, td->y0, td->r,BLACK);
            hasRadius = true;
            break;

          case TEST_FILLED_CIRCLE:
            display.fillCircle(td->x0, td->y0, td->r,BLACK);
            hasRadius = true;
            break;
          
          case TEST_BITMAP:
            display.drawBitmap(td->x0, td->y0, bird_wing_mid, 17, 12, BLACK);
            break;
        }

        //Display and Edit items
        
        enum {
          ITEM_TEST_ID,
          ITEM_X0,
          ITEM_Y0,
          ITEM_X1,
          ITEM_Y1,
          ITEM_WIDTH,
          ITEM_HEIGHT,
          ITEM_RADIUS,
          
          ITEM_COUNT
        };
        
        uint8_t listItemIDs[ITEM_COUNT]; 
        uint8_t listItemCount = 0;
        
        //add item Ids to the list of Ids
        for(uint8_t i = 0; i < sizeof(listItemIDs); i++)
        {
          if(i == ITEM_X1 && !hasX1)
            continue;
          if(i == ITEM_Y1 && !hasY1)
            continue;
          if(i == ITEM_WIDTH && !hasWidth)
            continue;
          if(i == ITEM_HEIGHT && !hasHeight)
            continue;
          if(i == ITEM_RADIUS && !hasRadius)
            continue;
          listItemIDs[listItemCount++] = i;
        }

        //handle navigation
        changeFocusOnUpDown(listItemCount);
        static uint8_t topItem = 1;
        if(focusedItem < topItem)
          topItem = focusedItem;
        while(focusedItem >= topItem + 6)
          topItem++;
        
        toggleEditModeOnSelectClicked();
        
        //fill list and edit items
        for(uint8_t line = 0; line < 6 && line < listItemCount; line++)
        {
          uint8_t ypos = 8 + line * 8;
          
          if((topItem - 1 + line) >= listItemCount)
            break;
          
          uint8_t itemID = listItemIDs[topItem - 1 + line];
          bool isFocused = (itemID == listItemIDs[focusedItem - 1]);
          bool edit = (isFocused && isEditMode);
          
          if(isFocused)
            drawCursor(36, ypos);
          
          display.setCursor(18, ypos);
          switch(itemID)
          {
            case ITEM_TEST_ID:
              {
                display.print(F("Fn:"));
                display.setCursor(44, ypos);
                strlcpy_P(textBuff, (const char*) &itemStr[td->testId], sizeof(textBuff));
                display.print(textBuff);
                if(edit)                  
                  td->testId = incDec(td->testId, 0, TEST_COUNT - 1, INCDEC_WRAP, INCDEC_SLOW);
              }
              break;
            
            case ITEM_X0:
              {
                if(hasX1)
                  display.print(F("x0:"));
                else
                  display.print(F("x:"));
                display.setCursor(44, ypos);
                display.print(td->x0);
                if(edit)                  
                  td->x0 = incDec(td->x0, 0, 255, INCDEC_WRAP, INCDEC_NORMAL_NO_SPEED_UP);
              }
              break;
              
            case ITEM_Y0:
              {
                if(hasY1)
                  display.print(F("y0:"));
                else
                  display.print(F("y:"));
                display.setCursor(44, ypos);
                display.print(td->y0);
                if(edit)                  
                  td->y0 = incDec(td->y0, 0, 255, INCDEC_WRAP, INCDEC_NORMAL_NO_SPEED_UP);
              }
              break;
              
            case ITEM_X1:
              {
                display.print(F("x1:"));
                display.setCursor(44, ypos);
                display.print(td->x1);
                if(edit)                  
                  td->x1 = incDec(td->x1, 0, 255, INCDEC_WRAP, INCDEC_NORMAL_NO_SPEED_UP);
              }
              break;
              
            case ITEM_Y1:
              {
                display.print(F("y1:"));
                display.setCursor(44, ypos);
                display.print(td->y1);
                if(edit)                  
                  td->y1 = incDec(td->y1, 0, 255, INCDEC_WRAP, INCDEC_NORMAL_NO_SPEED_UP);
              }
              break;
              
            case ITEM_WIDTH:
              {
                display.print(F("w:"));
                display.setCursor(44, ypos);
                display.print(td->w);
                if(edit)                  
                  td->w = incDec(td->w, 0, 255, INCDEC_WRAP, INCDEC_NORMAL_NO_SPEED_UP);
              }
              break;
              
            case ITEM_HEIGHT:
              {
                display.print(F("h:"));
                display.setCursor(44, ypos);
                display.print(td->h);
                if(edit)                  
                  td->h = incDec(td->h, 0, 255, INCDEC_WRAP, INCDEC_NORMAL_NO_SPEED_UP);
              }
              break;
              
            case ITEM_RADIUS:
              {
                display.print(F("r:"));
                display.setCursor(44, ypos);
                display.print(td->r);
                if(edit)                  
                  td->r = incDec(td->r, 0, 255, INCDEC_WRAP, INCDEC_NORMAL_NO_SPEED_UP);
              }
              break;
          }
        }
        
        //Draw scroll bar
        drawScrollBar(123, 8, listItemCount, topItem, 6, 6 * 8);
        
        //Exit
        if(heldButton == KEY_SELECT)
        {
          free(td); //free the memory
          td = NULL; //set the pointer to NULL to avoid dangling pointer issues
          changeToScreen(SCREEN_DEBUG);
        }
      }
      break;
    
    default:
      {
        changeToScreen(SCREEN_HOME);
      }
      break;
  }
}

#endif
