//GEMINI-pro DATASET v1.0 Category: Traffic Flow Simulation ; Style: minimalist
#include <stdlib.h>
#include <stdio.h>
#include <time.h>

#define NUM_CARS 100
#define ROAD_LENGTH 1000
#define MAX_SPEED 100
#define MIN_SPEED 0

typedef struct {
  int x;
  int speed;
} car;

int main() {
  srand(time(NULL));
  
  car cars[NUM_CARS];
  
  for (int i = 0; i < NUM_CARS; i++) {
    cars[i].x = rand() % ROAD_LENGTH;
    cars[i].speed = rand() % (MAX_SPEED - MIN_SPEED) + MIN_SPEED;
  }
  
  while (1) {
    for (int i = 0; i < NUM_CARS; i++) {
      cars[i].x += cars[i].speed;
      
      if (cars[i].x >= ROAD_LENGTH) {
        cars[i].x = 0;
      }
      
      for (int j = i + 1; j < NUM_CARS; j++) {
        if (cars[i].x == cars[j].x) {
          cars[i].speed = 0;
          cars[j].speed = 0;
        }
      }
    }
    
    for (int i = 0; i < NUM_CARS; i++) {
      printf("%d ", cars[i].x);
    }
    
    printf("\n");
    
    usleep(100000);
  }
  
  return 0;
}