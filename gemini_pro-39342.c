//GEMINI-pro DATASET v1.0 Category: Temperature monitor ; Style: artistic
#include <stdio.h>
#include <stdlib.h>

// Define the temperature sensor readings
#define SENSOR1_READING 25.5f
#define SENSOR2_READING 24.8f
#define SENSOR3_READING 26.2f

// Define the temperature thresholds
#define LOW_THRESHOLD 20.0f
#define HIGH_THRESHOLD 30.0f

// Define the alarm states
#define ALARM_OFF 0
#define ALARM_ON 1

// Main function
int main() {
  // Initialize the alarm state
  int alarm_state = ALARM_OFF;

  // Check the temperature sensor readings
  if (SENSOR1_READING < LOW_THRESHOLD || SENSOR1_READING > HIGH_THRESHOLD) {
    alarm_state = ALARM_ON;
  }
  if (SENSOR2_READING < LOW_THRESHOLD || SENSOR2_READING > HIGH_THRESHOLD) {
    alarm_state = ALARM_ON;
  }
  if (SENSOR3_READING < LOW_THRESHOLD || SENSOR3_READING > HIGH_THRESHOLD) {
    alarm_state = ALARM_ON;
  }

  // Print the alarm state
  if (alarm_state == ALARM_OFF) {
    printf("**|** **** **|** **** **|** **** **|** **** **|** ****\n");
    printf("   **|**    **|**    **|**    **|**    **|**    **|**\n");
    printf("      **|**  **|**  **|**  **|**  **|**  **|**  **|**\n");
    printf("         **|** **|** **|** **|** **|** **|** **|** **|**\n");
    printf("           **|**  **|**  **|**  **|**  **|**  **|**  **|**\n");
    printf("             **|**    **|**    **|**    **|**    **|**    **|**\n");
    printf("               **|** **** **|** **** **|** **** **|** **** **|**\n");
  } else {
    printf("**|** **** **|** **** **|** **** **|** **** **|** **** **|** ****\n");
    printf("   **|**    **|**    **|**    **|**    **|**    **|**    **|**\n");
    printf("      **|**  **|**  **|**  **|**  **|**  **|**  **|**  **|**\n");
    printf("         **|** **|** **|** **|** **|** **|** **|** **|** **|**\n");
    printf("           **|**  **|**  **|**  **|**  **|**  **|**  **|**  **|**\n");
    printf("             **|**    **|**    **|**    **|**    **|**    **|**    **|**\n");
    printf("               **|** **** **|** **** **|** **** **|** **** **|** **** **|**\n");
    for (int i = 0; i < 10; i++) {
      printf("\a");
    }
  }

  return 0;
}