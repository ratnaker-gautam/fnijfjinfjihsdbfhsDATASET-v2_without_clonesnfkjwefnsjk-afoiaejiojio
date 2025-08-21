//GEMINI-pro DATASET v1.0 Category: Traffic Flow Simulation ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
  srand(time(NULL));

  // Create a surrealist traffic simulation
  typedef struct {
    int x, y;
    int speed;
    int direction;
  } Car;

  Car cars[100];

  for (int i = 0; i < 100; i++) {
    cars[i].x = rand() % 1000;
    cars[i].y = rand() % 1000;
    cars[i].speed = rand() % 100;
    cars[i].direction = rand() % 4;
  }

  // Simulate the traffic flow
  for (int t = 0; t < 1000; t++) {
    for (int i = 0; i < 100; i++) {
      // Move the car
      switch (cars[i].direction) {
        case 0: // Up
          cars[i].y -= cars[i].speed;
          break;
        case 1: // Down
          cars[i].y += cars[i].speed;
          break;
        case 2: // Left
          cars[i].x -= cars[i].speed;
          break;
        case 3: // Right
          cars[i].x += cars[i].speed;
          break;
      }

      // Check for collisions
      for (int j = 0; j < 100; j++) {
        if (i == j) continue;

        if (cars[i].x == cars[j].x && cars[i].y == cars[j].y) {
          // Collision!
          cars[i].direction = rand() % 4;
          cars[j].direction = rand() % 4;
        }
      }
    }
  }

  // Print the final state of the traffic simulation
  for (int i = 0; i < 100; i++) {
    printf("Car %d: (%d, %d)\n", i, cars[i].x, cars[i].y);
  }

  return 0;
}