//GEMINI-pro DATASET v1.0 Category: Traffic Light Controller ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>

// Traffic light colors
#define RED 1
#define GREEN 2
#define YELLOW 3

// Traffic light states
#define GO 1
#define WAIT 2

// Traffic light durations (in seconds)
#define RED_DURATION 5
#define GREEN_DURATION 10
#define YELLOW_DURATION 3

// Initialize the traffic light
int color = RED;
int state = WAIT;

// Initialize the threads
pthread_t red_thread, green_thread, yellow_thread;

// Define the thread functions
void *red_function(void *arg) {
  while (1) {
    if (state == WAIT) {
      // Show the red light
      printf("** HONK! HONK! **\n");
      printf("Red light, stop right there!\n");
      printf("No more cars, I swear!\n");

      // Wait for the red duration
      sleep(RED_DURATION);

      // Change to the green state
      state = GO;
    }
  }

  return NULL;
}

void *green_function(void *arg) {
  while (1) {
    if (state == GO) {
      // Show the green light
      printf("** GO! GO! GO! **\n");
      printf("Green light, go ahead!\n");
      printf("Step on the gas, don't be dead!\n");

      // Wait for the green duration
      sleep(GREEN_DURATION);

      // Change to the yellow state
      state = WAIT;
    }
  }

  return NULL;
}

void *yellow_function(void *arg) {
  while (1) {
    if (state == WAIT) {
      // Show the yellow light
      printf("** SLOW DOWN! SLOW DOWN! **\n");
      printf("Yellow light, slow your roll!\n");
      printf("Hit the brakes, don't be a troll!\n");

      // Wait for the yellow duration
      sleep(YELLOW_DURATION);

      // Change to the red state
      color = RED;
    }
  }

  return NULL;
}

int main() {
  // Create the threads
  pthread_create(&red_thread, NULL, red_function, NULL);
  pthread_create(&green_thread, NULL, green_function, NULL);
  pthread_create(&yellow_thread, NULL, yellow_function, NULL);

  // Join the threads
  pthread_join(red_thread, NULL);
  pthread_join(green_thread, NULL);
  pthread_join(yellow_thread, NULL);

  return 0;
}