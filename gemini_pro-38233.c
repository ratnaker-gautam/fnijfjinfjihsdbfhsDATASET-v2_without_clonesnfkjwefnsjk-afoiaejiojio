//GEMINI-pro DATASET v1.0 Category: Traffic Flow Simulation ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROAD_LENGTH 100
#define MAX_CARS 100
#define MAX_SPEED 5

typedef struct {
  int x;
  int speed;
} car;

car cars[MAX_CARS];
int num_cars = 0;

void generate_cars() {
  for (int i = 0; i < MAX_CARS; i++) {
    cars[i].x = rand() % ROAD_LENGTH;
    cars[i].speed = rand() % MAX_SPEED + 1;
  }
}

void move_cars() {
  for (int i = 0; i < num_cars; i++) {
    cars[i].x += cars[i].speed;

    if (cars[i].x >= ROAD_LENGTH) {
      cars[i].x -= ROAD_LENGTH;
    }
  }
}

void draw_road() {
  for (int i = 0; i < ROAD_LENGTH; i++) {
    printf("-");
  }
  printf("\n");

  for (int i = 0; i < num_cars; i++) {
    printf("C");
  }
  printf("\n");
}

int main() {
  srand(time(NULL));

  generate_cars();

  while (1) {
    system("cls");
    move_cars();
    draw_road();
  }

  return 0;
}