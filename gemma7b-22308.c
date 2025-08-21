//Gemma-7B DATASET v1.0 Category: Traffic Flow Simulation ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_LANE 3
#define MAX_CARS 10

typedef struct Car {
  int lane;
  int position;
  int speed;
  int direction;
} Car;

Car cars[MAX_CARS];

void initialize_cars() {
  for (int i = 0; i < MAX_CARS; i++) {
    cars[i].lane = rand() % MAX_LANE;
    cars[i].position = rand() % 1000;
    cars[i].speed = rand() % 10;
    cars[i].direction = rand() % 2;
  }
}

void update_cars() {
  for (int i = 0; i < MAX_CARS; i++) {
    switch (cars[i].direction) {
      case 0:
        cars[i].position += cars[i].speed;
        break;
      case 1:
        cars[i].position -= cars[i].speed;
        break;
    }

    if (cars[i].position >= 1000) {
      cars[i].direction = 1;
      cars[i].position = 0;
    } else if (cars[i].position <= 0) {
      cars[i].direction = 0;
      cars[i].position = 1000;
    }
  }
}

void draw_traffic_flow() {
  for (int i = 0; i < MAX_LANE; i++) {
    for (int j = 0; j < MAX_CARS; j++) {
      if (cars[j].lane == i) {
        printf("%c ", cars[j].position);
      } else {
        printf(".");
      }
    }

    printf("\n");
  }
}

int main() {
  initialize_cars();
  update_cars();
  draw_traffic_flow();

  return 0;
}