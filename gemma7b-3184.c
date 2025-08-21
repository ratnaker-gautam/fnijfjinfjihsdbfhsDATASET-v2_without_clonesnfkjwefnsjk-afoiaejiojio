//Gemma-7B DATASET v1.0 Category: Traffic Light Controller ; Style: ephemeral
#include <stdio.h>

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

void update_traffic_lights() {
  for (int i = 0; i < NUM_LIGHTS; i++) {
    traffic_lights[i].timer++;

    if (traffic_lights[i].timer == traffic_lights[i].next_state) {
      traffic_lights[i].current_state = traffic_lights[i].next_state;
      traffic_lights[i].timer = 0;

      switch (traffic_lights[i].current_state) {
        case 0:
          printf("Red\n");
          break;
        case 1:
          printf("Yellow\n");
          break;
        case 2:
          printf("Green\n");
          break;
      }
    }
  }
}

int main() {
  initialize_traffic_lights();

  while (1) {
    update_traffic_lights();
    sleep(1);
  }

  return 0;
}