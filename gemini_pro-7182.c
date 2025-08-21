//GEMINI-pro DATASET v1.0 Category: Traffic Light Controller ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the states of the traffic light
#define RED 0
#define YELLOW 1
#define GREEN 2

// Define the duration of each state in seconds
#define RED_DURATION 10
#define YELLOW_DURATION 5
#define GREEN_DURATION 15

// Get the current time in seconds
int get_time() {
  time_t t = time(NULL);
  return (int)t;
}

// Change the state of the traffic light
void change_state(int *state) {
  *state = (*state + 1) % 3;
}

// Main function
int main() {
  // Initialize the state of the traffic light to RED
  int state = RED;
  
  // "Cutscenes"
  printf("Prepare yourself, for the ultimate traffic light experience!\n");
  printf("THE TRAFFIC LIGHTS ARE ABOUT TO TURN %s\n", "RED");
  printf("RED, RED, RED, RED, RED, RED!");
  
  // Infinite loop
  while (1) {
    // Get the current time
    int time = get_time();

    // Change the state of the traffic light if necessary
    if (time % RED_DURATION == 0) {
      change_state(&state);
    } else if (time % (RED_DURATION + YELLOW_DURATION) == 0) {
      change_state(&state);
    } else if (time % (RED_DURATION + YELLOW_DURATION + GREEN_DURATION) == 0) {
      change_state(&state);
    }

    // Print the current state of the traffic light
    switch (state) {
      case RED:
        printf("\nTHE TRAFFIC LIGHTS ARE NOW %s\n", "RED");
        printf("RED, RED, RED, RED, RED, RED!");
        break;
      case YELLOW:
        printf("\nCAUTION! THE TRAFFIC LIGHTS ARE NOW %s\n", "YELLOW");
        printf("YELLOW, YELLOW, YELLOW, YELLOW, YELLOW, YELLOW!\n");
        break;
      case GREEN:
        printf("\n\nTHE TRAFFIC LIGHTS ARE NOW %s\n", "GREEN");
        printf("GO, GO, GO, GO, GO, GO!\n");
        break;
    }

    // Sleep for 1 second
    sleep(1);
  }

  return 0;
}