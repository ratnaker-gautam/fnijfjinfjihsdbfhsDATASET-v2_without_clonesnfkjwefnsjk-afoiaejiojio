//Gemma-7B DATASET v1.0 Category: Traffic Flow Simulation ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_CARS 10
#define ROAD_LENGTH 20

typedef struct Car {
  int x, y;
  int direction;
  int speed;
  int lane;
} Car;

Car cars[MAX_CARS];

void initializeCars() {
  for (int i = 0; i < MAX_CARS; i++) {
    cars[i].x = 0;
    cars[i].y = ROAD_LENGTH - 1;
    cars[i].direction = 1;
    cars[i].speed = 1;
    cars[i].lane = 0;
  }
}

void moveCars() {
  for (int i = 0; i < MAX_CARS; i++) {
    switch (cars[i].direction) {
      case 1:
        cars[i].x++;
        break;
      case 2:
        cars[i].x--;
        break;
      case 3:
        cars[i].y--;
        break;
      case 4:
        cars[i].y++;
        break;
    }
  }
}

void collisionCheck() {
  for (int i = 0; i < MAX_CARS; i++) {
    for (int j = i; j < MAX_CARS; j++) {
      if (i != j && cars[i].x == cars[j].x && cars[i].y == cars[j].y) {
        printf("Collision!\n");
        exit(0);
      }
    }
  }
}

int main() {
  initializeCars();
  moveCars();
  collisionCheck();

  return 0;
}