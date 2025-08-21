//Gemma-7B DATASET v1.0 Category: Traffic Flow Simulation ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>

#define MAX_CARS 10

typedef struct car {
  int position;
  int direction;
  int speed;
} car;

car cars[MAX_CARS];

void update_traffic_flow() {
  for (int i = 0; i < MAX_CARS; i++) {
    switch (cars[i].direction) {
      case 0:
        cars[i].position++;
        if (cars[i].position == 10) {
          cars[i].direction = 1;
        }
        break;
      case 1:
        cars[i].position--;
        if (cars[i].position == 0) {
          cars[i].direction = 0;
        }
        break;
    }
  }
}

void draw_traffic_flow() {
  for (int i = 0; i < MAX_CARS; i++) {
    switch (cars[i].direction) {
      case 0:
        printf("->");
        break;
      case 1:
        printf("<-");
        break;
    }
  }
  printf("\n");
}

int main() {
  for (int i = 0; i < MAX_CARS; i++) {
    cars[i].position = rand() % 10;
    cars[i].direction = rand() % 2;
    cars[i].speed = rand() % 3;
  }

  update_traffic_flow();
  draw_traffic_flow();

  return 0;
}