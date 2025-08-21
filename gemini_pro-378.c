//GEMINI-pro DATASET v1.0 Category: Traffic Flow Simulation ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_CARS 100
#define MAX_SPEED 10
#define MIN_SPEED 1

typedef struct {
  int position;
  int speed;
} Car;

Car cars[MAX_CARS];

void initialize_cars() {
  for (int i = 0; i < MAX_CARS; i++) {
    cars[i].position = rand() % 100;
    cars[i].speed = rand() % (MAX_SPEED - MIN_SPEED) + MIN_SPEED;
  }
}

void move_cars() {
  for (int i = 0; i < MAX_CARS; i++) {
    cars[i].position += cars[i].speed;
  }
}

void check_collisions() {
  for (int i = 0; i < MAX_CARS; i++) {
    for (int j = i + 1; j < MAX_CARS; j++) {
      if (cars[i].position == cars[j].position) {
        printf("Collision between cars %d and %d at position %d\n", i, j, cars[i].position);
      }
    }
  }
}

void print_cars() {
  for (int i = 0; i < MAX_CARS; i++) {
    printf("Car %d: position = %d, speed = %d\n", i, cars[i].position, cars[i].speed);
  }
}

int main() {
  srand(time(NULL));

  initialize_cars();

  for (int i = 0; i < 100; i++) {
    move_cars();
    check_collisions();
  }

  print_cars();

  return 0;
}