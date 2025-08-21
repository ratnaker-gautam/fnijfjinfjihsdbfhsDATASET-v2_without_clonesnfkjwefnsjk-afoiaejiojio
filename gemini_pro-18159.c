//GEMINI-pro DATASET v1.0 Category: Traffic Flow Simulation ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROAD_LENGTH 100
#define MAX_CARS 100
#define MAX_SPEED 10

typedef struct car {
  int position;
  int speed;
} car;

car cars[MAX_CARS];

void initialize_cars() {
  for (int i = 0; i < MAX_CARS; i++) {
    cars[i].position = rand() % ROAD_LENGTH;
    cars[i].speed = rand() % MAX_SPEED;
  }
}

void move_cars() {
  for (int i = 0; i < MAX_CARS; i++) {
    cars[i].position += cars[i].speed;

    if (cars[i].position >= ROAD_LENGTH) {
      cars[i].position = 0;
    }
  }
}

void print_road() {
  for (int i = 0; i < ROAD_LENGTH; i++) {
    int num_cars_at_position = 0;

    for (int j = 0; j < MAX_CARS; j++) {
      if (cars[j].position == i) {
        num_cars_at_position++;
      }
    }

    if (num_cars_at_position > 0) {
      printf("%d", num_cars_at_position);
    } else {
      printf(".");
    }
  }
  printf("\n");
}

int main() {
  srand(time(NULL));

  initialize_cars();

  while (1) {
    move_cars();
    print_road();
  }

  return 0;
}