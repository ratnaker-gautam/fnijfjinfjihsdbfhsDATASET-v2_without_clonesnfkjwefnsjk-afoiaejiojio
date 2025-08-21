//GEMINI-pro DATASET v1.0 Category: Traffic Flow Simulation ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_CARS 100
#define NUM_LANES 3
#define MAX_SPEED 100

typedef struct {
  int x, y;
  int speed;
  int lane;
} car;

car cars[NUM_CARS];

void update_cars() {
  for (int i = 0; i < NUM_CARS; i++) {
    // Accelerate
    cars[i].speed += rand() % 3;
    if (cars[i].speed > MAX_SPEED) {
      cars[i].speed = MAX_SPEED;
    }

    // Move forward
    cars[i].x += cars[i].speed;

    // Check for collisions
    for (int j = i + 1; j < NUM_CARS; j++) {
      if (cars[i].x == cars[j].x && cars[i].lane == cars[j].lane) {
        // Collision!
        cars[i].speed = 0;
        cars[j].speed = 0;
      }
    }

    // Check for lane changes
    if (rand() % 100 < 5) {
      // Change lane
      cars[i].lane = (cars[i].lane + 1) % NUM_LANES;
    }
  }
}

void draw_cars() {
  for (int i = 0; i < NUM_CARS; i++) {
    printf("%d,%d,%d,%d\n", cars[i].x, cars[i].y, cars[i].speed, cars[i].lane);
  }
}

int main() {
  srand(time(NULL));

  // Initialize cars
  for (int i = 0; i < NUM_CARS; i++) {
    cars[i].x = rand() % 1000;
    cars[i].y = rand() % 1000;
    cars[i].speed = rand() % MAX_SPEED;
    cars[i].lane = rand() % NUM_LANES;
  }

  // Simulation loop
  while (1) {
    update_cars();
    draw_cars();
  }

  return 0;
}