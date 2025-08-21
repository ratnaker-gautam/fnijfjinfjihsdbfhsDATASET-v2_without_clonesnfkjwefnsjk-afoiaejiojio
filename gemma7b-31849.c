//Gemma-7B DATASET v1.0 Category: Traffic Light Controller ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#define NUM_LIGHTS 3

typedef struct TrafficLight {
  int current_state;
  int next_state;
  int timer;
} TrafficLight;

TrafficLight traffic_lights[NUM_LIGHTS];

void initialize_traffic_lights() {
  for (int i = 0; i < NUM_LIGHTS; i++) {
    traffic_lights[i].current_state = 0;
    traffic_lights[i].next_state = 1;
    traffic_lights[i].timer = 0;
  }
}

void control_traffic_lights() {
  while (1) {
    for (int i = 0; i < NUM_LIGHTS; i++) {
      traffic_lights[i].timer++;
      if (traffic_lights[i].timer == traffic_lights[i].next_state) {
        switch (traffic_lights[i].current_state) {
          case 0:
            printf("Traffic Light %d is Green\n", i + 1);
            traffic_lights[i].current_state = 1;
            traffic_lights[i].next_state = 2;
            break;
          case 1:
            printf("Traffic Light %d is Yellow\n", i + 1);
            traffic_lights[i].current_state = 2;
            traffic_lights[i].next_state = 0;
            break;
          case 2:
            printf("Traffic Light %d is Red\n", i + 1);
            traffic_lights[i].current_state = 0;
            traffic_lights[i].next_state = 1;
            break;
        }
        traffic_lights[i].timer = 0;
      }
    }

    sleep(1);
  }
}

int main() {
  initialize_traffic_lights();
  control_traffic_lights();

  return 0;
}