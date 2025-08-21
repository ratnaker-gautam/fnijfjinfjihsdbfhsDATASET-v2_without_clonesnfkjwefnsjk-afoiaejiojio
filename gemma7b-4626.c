//Gemma-7B DATASET v1.0 Category: Traffic Light Controller ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>

#define MAX_TIMINGS 5

typedef struct TrafficLight {
  int current_timing;
  int timings[MAX_TIMINGS];
  int current_state;
  enum State { STOP, GO, WAIT } state;
} TrafficLight;

TrafficLight traffic_light;

void update_traffic_light() {
  traffic_light.current_timing++;
  if (traffic_light.current_timing >= traffic_light.timings[traffic_light.current_state]) {
    switch (traffic_light.state) {
      case STOP:
        traffic_light.current_state = GO;
        break;
      case GO:
        traffic_light.current_state = WAIT;
        break;
      case WAIT:
        traffic_light.current_state = STOP;
        break;
    }
    traffic_light.current_timing = 0;
  }
}

int main() {
  traffic_light.current_timing = 0;
  traffic_light.timings[STOP] = 3;
  traffic_light.timings[GO] = 5;
  traffic_light.timings[WAIT] = 2;
  traffic_light.current_state = STOP;

  while (1) {
    update_traffic_light();
    switch (traffic_light.state) {
      case STOP:
        printf("STOP\n");
        break;
      case GO:
        printf("GO\n");
        break;
      case WAIT:
        printf("WAIT\n");
        break;
    }
    sleep(1);
  }
}