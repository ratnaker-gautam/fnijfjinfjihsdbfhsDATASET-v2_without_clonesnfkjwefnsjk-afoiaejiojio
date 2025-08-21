//GEMINI-pro DATASET v1.0 Category: Traffic Light Controller ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <pthread.h>
#include <unistd.h>

// Traffic light colors
#define RED  0
#define YELLOW 1
#define GREEN  2

// Traffic light states
#define STOPPED  0
#define CAUTION 1
#define GO      2

// Maximum time for each state in seconds
#define MAX_STOPPED_TIME 30
#define MAX_CAUTION_TIME 5
#define MAX_GO_TIME 15

// Traffic light thread
void *traffic_light(void *arg);

// Main function
int main() {
  // Seed the random number generator
  srand(time(NULL));

  // Create the traffic light thread
  pthread_t tid;
  pthread_create(&tid, NULL, traffic_light, NULL);

  // Join the traffic light thread
  pthread_join(tid, NULL);

  return 0;
}

// Traffic light thread
void *traffic_light(void *arg) {
  // Initialize the traffic light state
  int state = STOPPED;

  // Initialize the time remaining in each state
  int time_remaining = MAX_STOPPED_TIME;

  // Loop forever
  while (1) {
    // Print the current traffic light state
    switch (state) {
      case STOPPED:
        printf("RED\n");
        break;
      case CAUTION:
        printf("YELLOW\n");
        break;
      case GO:
        printf("GREEN\n");
        break;
    }

    // Decrement the time remaining in the current state
    time_remaining--;

    // Change the traffic light state if the time remaining has expired
    if (time_remaining == 0) {
      switch (state) {
        case STOPPED:
          state = CAUTION;
          time_remaining = MAX_CAUTION_TIME;
          break;
        case CAUTION:
          state = GO;
          time_remaining = MAX_GO_TIME;
          break;
        case GO:
          state = STOPPED;
          time_remaining = MAX_STOPPED_TIME;
          break;
      }
    }

    // Sleep for 1 second
    sleep(1);
  }

  return NULL;
}