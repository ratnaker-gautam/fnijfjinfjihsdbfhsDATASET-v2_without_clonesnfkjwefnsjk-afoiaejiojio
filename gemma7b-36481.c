//Gemma-7B DATASET v1.0 Category: Traffic Light Controller ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_LANES 3
#define MAX_TIME 5

typedef struct TrafficLight {
  int current_state;
  int next_state;
  int timer;
} TrafficLight;

TrafficLight traffic_lights[NUM_LANES];

void update_traffic_lights() {
  for (int i = 0; i < NUM_LANES; i++) {
    switch (traffic_lights[i].current_state) {
      case 0:
        traffic_lights[i].next_state = 1;
        traffic_lights[i].timer = MAX_TIME;
        break;
      case 1:
        traffic_lights[i].next_state = 2;
        traffic_lights[i].timer = MAX_TIME - 1;
        break;
      case 2:
        traffic_lights[i].next_state = 0;
        traffic_lights[i].timer = MAX_TIME - 2;
        break;
    }
  }
}

void display_traffic_lights() {
  for (int i = 0; i < NUM_LANES; i++) {
    switch (traffic_lights[i].current_state) {
      case 0:
        printf("Lane %d: Red\n", i + 1);
        break;
      case 1:
        printf("Lane %d: Yellow\n", i + 1);
        break;
      case 2:
        printf("Lane %d: Green\n", i + 1);
        break;
    }
  }
}

int main() {
  srand(time(NULL));

  for (int i = 0; i < NUM_LANES; i++) {
    traffic_lights[i].current_state = rand() % 3;
    traffic_lights[i].next_state = -1;
    traffic_lights[i].timer = MAX_TIME;
  }

  while (1) {
    update_traffic_lights();
    display_traffic_lights();
    sleep(1);
  }

  return 0;
}