//GEMINI-pro DATASET v1.0 Category: Traffic Flow Simulation ; Style: brave
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#define ROAD_LENGTH 100
#define NUM_CARS 10

typedef struct Car {
  int position;
  int speed;
} Car;

Car cars[NUM_CARS];

void initialize_cars() {
  for (int i = 0; i < NUM_CARS; i++) {
    cars[i].position = rand() % ROAD_LENGTH;
    cars[i].speed = rand() % 10 + 1;
  }
}

void update_cars() {
  for (int i = 0; i < NUM_CARS; i++) {
    cars[i].position += cars[i].speed;
    if (cars[i].position >= ROAD_LENGTH) {
      cars[i].position -= ROAD_LENGTH;
    }
    for (int j = i + 1; j < NUM_CARS; j++) {
      if (cars[i].position == cars[j].position) {
        cars[i].speed = 0;
        cars[j].speed = 0;
      }
    }
  }
}

void draw_road() {
  for (int i = 0; i < ROAD_LENGTH; i++) {
    bool car_present = false;
    for (int j = 0; j < NUM_CARS; j++) {
      if (cars[j].position == i) {
        car_present = true;
        break;
      }
    }
    if (car_present) {
      printf("X");
    } else {
      printf("-");
    }
  }
  printf("\n");
}

int main() {
  initialize_cars();
  while (true) {
    update_cars();
    draw_road();
    usleep(100000);
  }
  return 0;
}