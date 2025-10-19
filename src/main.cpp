// #include <Arduino_FreeRTOS.h>
#include <HardwareSerial.h>
#define mainDELAY_LOOP_COUNT  0xffff

/* The task function. */
void vTaskFunction( void *pvParameters );

/* Define the strings that will be passed in as the task parameters.  These are
defined const and off the stack to ensure they remain valid when the tasks are
executing. */
const char *pcTextForTask1 = "Task 1 is running\r\n";
const char *pcTextForTask2 = "Task 2 is running\r\n";

/*-----------------------------------------------------------*/

void setup( void )
{
  Serial.begin(9600);
  /* Create one of the two tasks. */
  xTaskCreate(  vTaskFunction,      /* Pointer to the function that implements the task. */
    "Task 1",       /* Text name for the task.  This is to facilitate debugging only. */
    2000,          /* Stack depth - most small microcontrollers will use much less stack than this. */
    (void*)pcTextForTask1,  /* Pass the text to be printed in as the task parameter. */
     1,            /* This task will run at priority 1. */
    NULL );         /* We are not using the task handle. */

  
  xTaskCreate( vTaskFunction, "Task 2", 2000, (void*)pcTextForTask2, 1, NULL );

  for( ;; );

}
/*-----------------------------------------------------------*/

void vTaskFunction( void *pvParameters )
{
  char *pcTaskName;
  volatile unsigned long ul;


  pcTaskName = ( char * ) pvParameters;

  for( ;; )
  {
    Serial.print( pcTaskName );
    for( ul = 0; ul < mainDELAY_LOOP_COUNT; ul++ );
  }
}
//------------------------------------------------------------------------------
void loop() {}

