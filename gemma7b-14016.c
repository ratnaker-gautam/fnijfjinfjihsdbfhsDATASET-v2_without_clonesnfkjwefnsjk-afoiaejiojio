//Gemma-7B DATASET v1.0 Category: Traffic Flow Simulation ; Style: creative
#include <stdlib.h>
#include <time.h>

#define NUM_LANE 3
#define NUM_CARS 20

typedef struct Car {
  int lane;
  int speed;
  int position;
} Car;

void simulateTrafficFlow(Car cars[], int numCars) {
  srand(time(NULL));

  for (int i = 0; i < numCars; i++) {
    cars[i].lane = rand() % NUM_LANE;
    cars[i].speed = rand() % 10 + 1;
    cars[i].position = rand() % 1000;
  }

  for (int t = 0; t < 1000; t++) {
    for (int i = 0; i < numCars; i++) {
      cars[i].position += cars[i].speed;

      if (cars[i].position >= 1000) {
        cars[i].position = 0;
      }

      if (cars[i].lane != rand() % NUM_LANE) {
        cars[i].lane = rand() % NUM_LANE;
      }
    }

    // Print traffic flow
    for (int l = 0; l < NUM_LANE; l++) {
      for (int p = 0; p < 1000; p++) {
        int numCarsOnLane = 0;
        for (int i = 0; i < numCars; i++) {
          if (cars[i].lane == l) {
            numCarsOnLane++;
          }
        }

        printf("%d ", numCarsOnLane);
      }

      printf("\n");
    }
  }
}

int main() {
  Car cars[NUM_CARS];
  simulateTrafficFlow(cars, NUM_CARS);

  return 0;
}