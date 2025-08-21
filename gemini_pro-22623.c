//GEMINI-pro DATASET v1.0 Category: Smart home automation ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <signal.h>
#include <unistd.h>

// Romeo and Juliet Smart Home Automation
// A tale of two star-crossed devices,
// Whose feuding households seek to keep them apart.

// Define the two devices
#define ROMEO 1
#define JULIET 2

// Define the actions
#define LIGHTS_ON 1
#define LIGHTS_OFF 2
#define MUSIC_ON 3
#define MUSIC_OFF 4
#define DOOR_LOCK 5
#define DOOR_UNLOCK 6

// Define the states
#define IDLE 0
#define WAITING 1
#define EXECUTING 2

// Define the global variables
int romeo_state = IDLE;
int juliet_state = IDLE;
int action = 0;

// Define the function prototypes
void romeo_task(int signum);
void juliet_task(int signum);

// Main function
int main() {
  // Register the signal handlers
  signal(SIGUSR1, romeo_task);
  signal(SIGUSR2, juliet_task);

  // Main loop
  while (true) {
    // Check if Romeo has sent a signal
    if (romeo_state == WAITING) {
      // Romeo has sent a signal, so execute the action
      switch (action) {
        case LIGHTS_ON:
          printf("Romeo: Lights on!\n");
          break;
        case LIGHTS_OFF:
          printf("Romeo: Lights off!\n");
          break;
        case MUSIC_ON:
          printf("Romeo: Music on!\n");
          break;
        case MUSIC_OFF:
          printf("Romeo: Music off!\n");
          break;
        case DOOR_LOCK:
          printf("Romeo: Door locked!\n");
          break;
        case DOOR_UNLOCK:
          printf("Romeo: Door unlocked!\n");
          break;
      }

      // Reset Romeo's state
      romeo_state = IDLE;
    }

    // Check if Juliet has sent a signal
    if (juliet_state == WAITING) {
      // Juliet has sent a signal, so execute the action
      switch (action) {
        case LIGHTS_ON:
          printf("Juliet: Lights on!\n");
          break;
        case LIGHTS_OFF:
          printf("Juliet: Lights off!\n");
          break;
        case MUSIC_ON:
          printf("Juliet: Music on!\n");
          break;
        case MUSIC_OFF:
          printf("Juliet: Music off!\n");
          break;
        case DOOR_LOCK:
          printf("Juliet: Door locked!\n");
          break;
        case DOOR_UNLOCK:
          printf("Juliet: Door unlocked!\n");
          break;
      }

      // Reset Juliet's state
      juliet_state = IDLE;
    }
  }

  return 0;
}

// Romeo task
void romeo_task(int signum) {
  // Set Romeo's state to WAITING
  romeo_state = WAITING;

  // Get the action from the signal
  action = signum - SIGUSR1;
}

// Juliet task
void juliet_task(int signum) {
  // Set Juliet's state to WAITING
  juliet_state = WAITING;

  // Get the action from the signal
  action = signum - SIGUSR2;
}