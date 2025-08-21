//Gemma-7B DATASET v1.0 Category: Traffic Flow Simulation ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
  // Traffic Light Array
  int traffic_light[4] = {0, 0, 0, 0};

  // Car Array
  int car[10] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0};

  // Timer
  int timer = 0;

  // Main Loop
  while (1) {
    // Timer Increment
    timer++;

    // Traffic Light Sequence
    if (timer % 10 == 0) {
      traffic_light[0] = (traffic_light[0] + 1) % 3;
      traffic_light[1] = (traffic_light[1] + 1) % 3;
      traffic_light[2] = (traffic_light[2] + 1) % 3;
      traffic_light[3] = (traffic_light[3] + 1) % 3;
    }

    // Car Movement
    for (int i = 0; i < 10; i++) {
      if (car[i] == 1) {
        car[i] = (car[i] - 1) % 4;
      }
    }

    // Display Traffic Light Status
    printf("Traffic Lights:");
    for (int i = 0; i < 4; i++) {
      switch (traffic_light[i]) {
        case 0:
          printf(" Red");
          break;
        case 1:
          printf(" Yellow");
          break;
        case 2:
          printf(" Green");
          break;
      }
      if (i < 3) {
        printf(", ");
      }
    }

    // Display Car Positions
    printf("\nCars:");
    for (int i = 0; i < 10; i++) {
      switch (car[i]) {
        case 0:
          printf(" Left");
          break;
        case 1:
          printf(" Straight");
          break;
        case 2:
          printf(" Right");
          break;
        case 3:
          printf(" Stop");
          break;
      }
      if (i < 9) {
        printf(", ");
      }
    }

    // Sleep
    sleep(1);
  }
}