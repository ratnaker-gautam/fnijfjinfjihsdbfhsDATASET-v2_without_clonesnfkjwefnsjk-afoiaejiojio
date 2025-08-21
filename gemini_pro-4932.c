//GEMINI-pro DATASET v1.0 Category: Traffic Light Controller ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_STATES 3
#define NUM_LANES 4

typedef struct {
  int state;
  int time_remaining;
} Lane;

typedef struct {
  Lane lanes[NUM_LANES];
} TrafficLight;

// Initialize the traffic light.
void init_traffic_light(TrafficLight *light) {
  for (int i = 0; i < NUM_LANES; i++) {
    light->lanes[i].state = 0;
    light->lanes[i].time_remaining = 0;
  }
}

// Update the state of the traffic light.
void update_traffic_light(TrafficLight *light) {
  for (int i = 0; i < NUM_LANES; i++) {
    if (light->lanes[i].time_remaining > 0) {
      light->lanes[i].time_remaining--;
    }

    if (light->lanes[i].time_remaining == 0) {
      light->lanes[i].state = (light->lanes[i].state + 1) % NUM_STATES;
      light->lanes[i].time_remaining = rand() % 10 + 1;
    }
  }
}

// Print the state of the traffic light.
void print_traffic_light(TrafficLight *light) {
  printf("Traffic Light State:\n");
  for (int i = 0; i < NUM_LANES; i++) {
    printf("Lane %d: %s (%d seconds remaining)\n", i + 1,
           light->lanes[i].state == 0 ? "Green" : (light->lanes[i].state == 1 ? "Yellow" : "Red"),
           light->lanes[i].time_remaining);
  }
}

int main() {
  // Seed the random number generator.
  srand(time(NULL));

  // Initialize the traffic light.
  TrafficLight light;
  init_traffic_light(&light);

  // Update the traffic light 100 times.
  for (int i = 0; i < 100; i++) {
    update_traffic_light(&light);
    print_traffic_light(&light);
    printf("\n");
  }

  return 0;
}