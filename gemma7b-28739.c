//Gemma-7B DATASET v1.0 Category: Traffic Light Controller ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_LANES 3
#define MAX_TIME 5

typedef enum LightState { RED, YELLOW, GREEN } LightState;

LightState currentLightState = RED;

void updateLightState() {
  switch (currentLightState) {
    case RED:
      currentLightState = YELLOW;
      break;
    case YELLOW:
      currentLightState = GREEN;
      break;
    case GREEN:
      currentLightState = RED;
      break;
  }
}

void displayLightState() {
  switch (currentLightState) {
    case RED:
      printf("Red");
      break;
    case YELLOW:
      printf("Yellow");
      break;
    case GREEN:
      printf("Green");
      break;
  }
}

int main() {
  srand(time(NULL));

  for (int i = 0; i < MAX_TIME; i++) {
    updateLightState();
    displayLightState();
    printf("\n");
    sleep(rand() % 2);
  }

  return 0;
}