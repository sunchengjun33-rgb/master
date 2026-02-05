/**************************************************************************************************
  Filename:       timeapp_clock.c


  Description:    Time clock display and timekeeping for Time App.


**************************************************************************************************/

/*********************************************************************
 * INCLUDES
 */

#include "bcomdef.h"
#include "OSAL.h"
#include "OSAL_Clock.h"
#include "timeapp.h"
#include "log.h"

/*********************************************************************
 * MACROS
 */

/*********************************************************************
 * CONSTANTS
 */


/*********************************************************************
 * TYPEDEFS
 */

/*********************************************************************
 * GLOBAL VARIABLES
 */

/*********************************************************************
 * EXTERNAL VARIABLES
 */

/*********************************************************************
 * EXTERNAL FUNCTIONS
 */

/*********************************************************************
 * LOCAL VARIABLES
 */

// Month string
static const char timeAppMonthStr[12][3] =
{
  {'J', 'a', 'n'},
  {'F', 'e', 'b'},
  {'M', 'a', 'r'},
  {'A', 'p', 'r'},
  {'M', 'a', 'y'},
  {'J', 'u', 'n'},
  {'J', 'u', 'l'},
  {'A', 'u', 'g'},
  {'S', 'e', 'p'},
  {'O', 'c', 't'},
  {'N', 'o', 'v'},
  {'D', 'e', 'c'}
};

/*********************************************************************
 * LOCAL FUNCTIONS
 */

static char *num2Str( char *pStr, uint8 num );

/*********************************************************************
 * @fn      num2Str()
 *
 * @brief   Convert unsigned int 0-99 to decimal digit string.
 *
 * @return  pointer to string
 */
static char *num2Str( char *pStr, uint8 num )
{
  *pStr++ = (num / 10) + '0';
  *pStr++ = (num % 10) + '0';
  
  return pStr;
}

/*********************************************************************
 * @fn      timeAppClockDisplay()
 *
 * @brief   Write the clock time to the display.
 *
 * @return  none
 */
void timeAppClockDisplay( void )
{
  char          displayBuf[16];
  char          *p = displayBuf;
  UTCTimeStruct time;
  
  // Get time structure from OSAL
  osal_ConvertUTCTime( &time, osal_getClock() );
  
  // Display is in the format:
  // HH:MM MmmDD YYYY
  
  p = num2Str( p, time.hour );
  *p++ = ':';
  p = num2Str( p, time.minutes );
  *p++ = ' ';

  *p++ = timeAppMonthStr[time.month][0];  
  *p++ = timeAppMonthStr[time.month][1];
  *p++ = timeAppMonthStr[time.month][2];

  p = num2Str( p, time.day + 1 );
  *p++ = ' ';
  
  _ltoa( time.year, (uint8 *) p, 10 );
  
  LOG( "%s\r\n",displayBuf);  
}

/*********************************************************************
 * @fn      timeAppClockInit()
 *
 * @brief   Initialize the Time App clock.
 *
 * @return  none
 */
void timeAppClockInit( void )
{
  // Update the clock display
  timeAppClockDisplay();
}

/*********************************************************************
 * @fn      timeAppClockSet()
 *
 * @brief   Set the clock. 
 *
 * @param   pData - Pointer to a Date Time characteristic structure
 *
 * @return  none
 */
void timeAppClockSet( uint8 *pData )
{
  UTCTimeStruct time;
  
  // Parse time service structure to OSAL time structure
  time.year = BUILD_UINT16(pData[0], pData[1]);
  if ( time.year == 0 )
  {
    time.year = 2000;
  }
  pData += 2;
  time.month = *pData++;
  if ( time.month > 0 )
  {
    time.month--;
  }
  time.day = *pData++;
  if ( time.day > 0 )
  {
    time.day--;
  }
  time.hour = *pData++;
  time.minutes = *pData++;
  time.seconds = *pData;
  
  // Update OSAL time
  osal_setClock( osal_ConvertUTCSecs( &time ) );
  
  timeAppClockDisplay();
}

/*********************************************************************
*********************************************************************/
