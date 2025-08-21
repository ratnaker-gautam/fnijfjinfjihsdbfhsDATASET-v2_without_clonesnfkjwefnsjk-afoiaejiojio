//Gemma-7B DATASET v1.0 Category: Traffic Light Controller ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#define NUM_LANES 3
#define TIMEOUT 5

typedef struct traffic_light {
  int current_state;
  int next_state;
  int timer;
  int lanes[NUM_LANES];
} traffic_light_t;

traffic_light_t traffic_light;

void initialize_traffic_light() {
  traffic_light.current_state = 0;
  traffic_light.next_state = 1;
  traffic_light.timer = 0;
  for (int i = 0; i < NUM_LANES; i++) {
    traffic_light.lanes[i] = 0;
  }
}

void control_traffic_light() {
  switch (traffic_light.current_state) {
    case 0:
      traffic_light.lanes[0] = 1;
      traffic_light.timer = TIMEOUT;
      break;
    case 1:
      traffic_light.lanes[1] = 1;
      traffic_light.timer = TIMEOUT;
      break;
    case 2:
      traffic_light.lanes[2] = 1;
      traffic_light.timer = TIMEOUT;
      break;
  }

  traffic_light.current_state = traffic_light.next_state;

  if (traffic_light.timer > 0) {
    sleep(1);
  } else {
    initialize_traffic_light();
  }
}

int main() {
  initialize_traffic_light();

  while (1) {
    control_traffic_light();
  }

  return 0;
}