//Code Llama-13B DATASET v1.0 Category: Traffic Light Controller ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>

#define GREEN 0
#define YELLOW 1
#define RED 2

typedef struct {
  int state;
  int duration;
} TrafficLight;

void print_state(TrafficLight light) {
  switch (light.state) {
    case GREEN:
      printf("Green\n");
      break;
    case YELLOW:
      printf("Yellow\n");
      break;
    case RED:
      printf("Red\n");
      break;
    default:
      printf("Invalid state\n");
  }
}

void update_state(TrafficLight* light) {
  if (light->state == GREEN) {
    light->state = YELLOW;
    light->duration = 5;
  } else if (light->state == YELLOW) {
    light->state = RED;
    light->duration = 20;
  } else if (light->state == RED) {
    light->state = GREEN;
    light->duration = 30;
  }
}

void countdown(TrafficLight* light) {
  light->duration--;
  if (light->duration == 0) {
    update_state(light);
    print_state(*light);
  }
}

int main() {
  TrafficLight light = {GREEN, 30};
  print_state(light);
  while (1) {
    countdown(&light);
    sleep(1);
  }
  return 0;
}