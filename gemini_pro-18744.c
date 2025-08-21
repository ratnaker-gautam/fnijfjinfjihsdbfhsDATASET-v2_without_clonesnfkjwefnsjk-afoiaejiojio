//GEMINI-pro DATASET v1.0 Category: Traffic Flow Simulation ; Style: automated
// traffic flow simulation

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define N_CARS 100
#define ROAD_LENGTH 1000
#define MAX_SPEED 50

typedef struct {
  int position;
  int speed;
} car_t;

car_t cars[N_CARS];

void init_cars() {
  for (int i = 0; i < N_CARS; i++) {
    cars[i].position = rand() % ROAD_LENGTH;
    cars[i].speed = rand() % MAX_SPEED + 1;
  }
}

void move_cars() {
  for (int i = 0; i < N_CARS; i++) {
    int new_position = cars[i].position + cars[i].speed;
    if (new_position >= ROAD_LENGTH) {
      new_position -= ROAD_LENGTH;
    }
    int car_ahead_position = cars[(i + 1) % N_CARS].position;
    if (new_position >= car_ahead_position) {
      new_position = car_ahead_position - 1;
    }
    cars[i].position = new_position;
  }
}

void print_road() {
  for (int i = 0; i < N_CARS; i++) {
    for (int j = 0; j < cars[i].position; j++) {
      printf(" ");
    }
    printf("%c", '#');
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