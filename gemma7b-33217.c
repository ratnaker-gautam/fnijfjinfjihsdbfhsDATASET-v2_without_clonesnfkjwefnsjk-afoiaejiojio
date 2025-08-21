//Gemma-7B DATASET v1.0 Category: Traffic Light Controller ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_LANES 3

typedef struct TrafficLight {
  int current_state;
  int next_state;
  int timer;
} TrafficLight;

TrafficLight traffic_lights[NUM_LANES];

void initialize_traffic_lights() {
  for (int i = 0; i < NUM_LANES; i++) {
    traffic_lights[i].current_state = 0;
    traffic_lights[i].next_state = 1;
    traffic_lights[i].timer = 0;
  }
}

void update_traffic_lights() {
  for (int i = 0; i < NUM_LANES; i++) {
    traffic_lights[i].timer++;
    if (traffic_lights[i].timer >= traffic_lights[i].next_state) {
      traffic_lights[i].current_state = traffic_lights[i].next_state;
      traffic_lights[i].timer = 0;
    }
  }
}

int main() {
  initialize_traffic_lights();

  while (1) {
    update_traffic_lights();

    for (int i = 0; i < NUM_LANES; i++) {
      switch (traffic_lights[i].current_state) {
        case 0:
          printf("Lane %d: Red\n", i);
          break;
        case 1:
          printf("Lane %d: Yellow\n", i);
          break;
        case 2:
          printf("Lane %d: Green\n", i);
          break;
      }
    }

    sleep(1);
  }
}