//Gemma-7B DATASET v1.0 Category: Traffic Light Controller ; Style: secure
#include <stdint.h>
#include <stdbool.h>

#define NUM_LIGHTS 3

typedef struct TrafficLight {
  bool red;
  bool yellow;
  bool green;
} TrafficLight;

TrafficLight trafficLights[NUM_LIGHTS];

void initTrafficLights() {
  for (int i = 0; i < NUM_LIGHTS; i++) {
    trafficLights[i].red = trafficLights[i].yellow = trafficLights[i].green = false;
  }
}

void updateTrafficLights() {
  bool currentLight = trafficLights[0].red;

  for (int i = 0; i < NUM_LIGHTS; i++) {
    switch (i) {
      case 0:
        trafficLights[i].red = currentLight;
        break;
      case 1:
        trafficLights[i].yellow = currentLight;
        break;
      case 2:
        trafficLights[i].green = currentLight;
        break;
    }
  }

  currentLight = !currentLight;
  trafficLights[0].red = currentLight;
}

int main() {
  initTrafficLights();

  while (1) {
    updateTrafficLights();

    // Add your own code here to control the traffic lights
  }

  return 0;
}