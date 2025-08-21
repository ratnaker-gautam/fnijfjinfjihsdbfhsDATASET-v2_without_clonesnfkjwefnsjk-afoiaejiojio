//GEMINI-pro DATASET v1.0 Category: Traffic Flow Simulation ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_CARS 100
#define ROAD_LENGTH 1000
#define MAX_SPEED 10

typedef struct {
  int position;
  int speed;
} car;

void initialize_cars(car *cars) {
  for (int i = 0; i < NUM_CARS; i++) {
    cars[i].position = rand() % ROAD_LENGTH;
    cars[i].speed = rand() % MAX_SPEED;
  }
}

void update_cars(car *cars) {
  for (int i = 0; i < NUM_CARS; i++) {
    cars[i].position += cars[i].speed;

    // Wrap around if car goes off the road
    if (cars[i].position >= ROAD_LENGTH) {
      cars[i].position -= ROAD_LENGTH;
    }

    // Slow down if car is too close to the car in front
    if (i > 0 && cars[i].position - cars[i - 1].position < 10) {
      cars[i].speed--;
    }
  }
}

void display_cars(car *cars) {
  for (int i = 0; i < ROAD_LENGTH; i++) {
    printf("-");
  }
  printf("\n");

  for (int i = 0; i < NUM_CARS; i++) {
    printf("|");

    for (int j = 0; j < cars[i].position; j++) {
      printf(" ");
    }

    printf("C");

    for (int j = cars[i].position + 1; j < ROAD_LENGTH; j++) {
      printf(" ");
    }

    printf("|\n");
  }

  for (int i = 0; i < ROAD_LENGTH; i++) {
    printf("-");
  }
  printf("\n");
}

int main() {
  srand(time(NULL));

  car cars[NUM_CARS];

  initialize_cars(cars);

  for (int i = 0; i < 100; i++) {
    update_cars(cars);
    display_cars(cars);
    sleep(1);
  }

  return 0;
}