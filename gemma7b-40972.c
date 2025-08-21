//Gemma-7B DATASET v1.0 Category: Traffic Light Controller ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>

#define MAX_DELAY 5

typedef enum TrafficLightState {
  STOP,
  YELLOW,
  GREEN
} TrafficLightState;

TrafficLightState trafficLightState = STOP;

void updateTrafficLight() {
  switch (trafficLightState) {
    case STOP:
      trafficLightState = YELLOW;
      break;
    case YELLOW:
      trafficLightState = GREEN;
      break;
    case GREEN:
      trafficLightState = STOP;
      break;
  }
}

void displayTrafficLight() {
  switch (trafficLightState) {
    case STOP:
      printf("STOP");
      break;
    case YELLOW:
      printf("YELLOW");
      break;
    case GREEN:
      printf("GREEN");
      break;
  }
}

int main() {
  int delay = 0;

  while (1) {
    updateTrafficLight();
    displayTrafficLight();

    delay++;

    if (delay >= MAX_DELAY) {
      delay = 0;
    }

    sleep(1);
  }
}