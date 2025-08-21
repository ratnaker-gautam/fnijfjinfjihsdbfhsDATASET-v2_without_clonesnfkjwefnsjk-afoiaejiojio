//GEMINI-pro DATASET v1.0 Category: Traffic Flow Simulation ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROAD_SIZE 100
#define CAR_COUNT 10

typedef struct Car {
  int position;
  int speed;
} Car;

Car cars[CAR_COUNT];

void init_cars() {
  for (int i = 0; i < CAR_COUNT; i++) {
    cars[i].position = rand() % ROAD_SIZE;
    cars[i].speed = rand() % 10 + 1;
  }
}

void move_cars() {
  for (int i = 0; i < CAR_COUNT; i++) {
    cars[i].position += cars[i].speed;
    if (cars[i].position >= ROAD_SIZE) {
      cars[i].position -= ROAD_SIZE;
    }
  }
}

void print_road() {
  for (int i = 0; i < ROAD_SIZE; i++) {
    int car_count = 0;
    for (int j = 0; j < CAR_COUNT; j++) {
      if (cars[j].position == i) {
        car_count++;
      }
    }
    if (car_count == 0) {
      printf(".");
    } else {
      printf("%d", car_count);
    }
  }
  printf("\n");
}

int main() {
  srand(time(NULL));
  init_cars();
  while (1) {
    move_cars();
    print_road();
    usleep(100000);
  }
  return 0;
}