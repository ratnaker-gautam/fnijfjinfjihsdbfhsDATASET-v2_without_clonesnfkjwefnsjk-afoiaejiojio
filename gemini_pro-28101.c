//GEMINI-pro DATASET v1.0 Category: Temperature monitor ; Style: happy
#include <stdio.h>
#include <stdlib.h>

// Thermometer constants
#define TEMP_MIN -10
#define TEMP_MAX 60
#define TEMP_CRITICAL 40

// Thermometer states
#define STATE_NORMAL 0
#define STATE_WARNING 1
#define STATE_CRITICAL 2

// Function to check if the temperature is within normal range
int check_temperature(int temp) {
  if (temp < TEMP_MIN || temp > TEMP_MAX) {
    return STATE_CRITICAL;
  } else if (temp >= TEMP_CRITICAL) {
    return STATE_WARNING;
  } else {
    return STATE_NORMAL;
  }
}

// Function to print the temperature status
void print_temperature_status(int temp, int state) {
  switch (state) {
    case STATE_NORMAL:
      printf("The temperature is normal (%d degrees Celsius).\n", temp);
      break;
    case STATE_WARNING:
      printf("The temperature is high (%d degrees Celsius). Please be aware.\n", temp);
      break;
    case STATE_CRITICAL:
      printf("The temperature is critical (%d degrees Celsius). Seek help immediately!\n", temp);
      break;
    default:
      printf("Invalid temperature state.\n");
      break;
  }
}

int main() {
  // Initialize the temperature
  int temp = 25;

  // Check the temperature and print the status
  int state = check_temperature(temp);
  print_temperature_status(temp, state);

  // Loop until the temperature is normal
  while (state != STATE_NORMAL) {
    // Decrease the temperature by 1 degree
    temp--;

    // Check the temperature and print the status
    state = check_temperature(temp);
    print_temperature_status(temp, state);
  }

  // Celebrate!
  printf("Congratulations! The temperature is now normal (%d degrees Celsius).\n", temp);
  printf("Yay! You did it!\n");

  return 0;
}