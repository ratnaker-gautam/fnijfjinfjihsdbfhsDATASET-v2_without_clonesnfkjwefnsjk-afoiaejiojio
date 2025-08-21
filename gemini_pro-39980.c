//GEMINI-pro DATASET v1.0 Category: Traffic Flow Simulation ; Style: light-weight
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROAD_LENGTH 100
#define CARS_COUNT 10

typedef struct car {
  int position;
  int speed;
  bool stopped;
} car_t;

void init_road(car_t cars[]) {
  for (int i = 0; i < CARS_COUNT; i++) {
    cars[i].position = rand() % ROAD_LENGTH;
    cars[i].speed = rand() % 10 + 1;
    cars[i].stopped = false;
  }
}

void update_road(car_t cars[]) {
  for (int i = 0; i < CARS_COUNT; i++) {
    if (!cars[i].stopped) {
      cars[i].position += cars[i].speed;
    }
    if (cars[i].position >= ROAD_LENGTH) {
      cars[i].position = 0;
    }

    for (int j = i + 1; j < CARS_COUNT; j++) {
      if (cars[i].position == cars[j].position) {
        cars[i].stopped = true;
        cars[j].stopped = true;
      }
    }
  }
}

void print_road(car_t cars[]) {
  for (int i = 0; i < ROAD_LENGTH; i++) {
    bool has_car = false;
    for (int j = 0; j < CARS_COUNT; j++) {
      if (cars[j].position == i) {
        printf("C");
        has_car = true;
      }
    }
    if (!has_car) {
      printf("-");
    }
  }
  printf("\n");
}

int main() {
  srand(time(NULL));

  car_t cars[CARS_COUNT];
  init_road(cars);

  while (true) {
    system("clear");
    
    update_road(cars);
    print_road(cars);

    usleep(100000);
  }

  return 0;
}