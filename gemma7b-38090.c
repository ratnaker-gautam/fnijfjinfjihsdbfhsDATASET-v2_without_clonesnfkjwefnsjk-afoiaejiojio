//Gemma-7B DATASET v1.0 Category: Traffic Flow Simulation ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>

#define MAX_CARS 10

typedef struct Car {
  int position;
  int direction;
  int speed;
} Car;

Car cars[MAX_CARS];

void move_cars() {
  for (int i = 0; i < MAX_CARS; i++) {
    switch (cars[i].direction) {
      case 0:
        cars[i].position++;
        break;
      case 1:
        cars[i].position--;
        break;
      case 2:
        cars[i].position++;
        break;
      case 3:
        cars[i].position--;
        break;
    }
  }
}

void draw_road() {
  for (int i = 0; i < 20; i++) {
    for (int j = 0; j < 80; j++) {
      if (j == cars[0].position) {
        printf("O ");
      } else if (j == cars[1].position) {
        printf("O ");
      } else if (j == cars[2].position) {
        printf("O ");
      } else {
        printf("- ");
      }
    }
    printf("\n");
  }
}

int main() {
  for (int i = 0; i < MAX_CARS; i++) {
    cars[i].position = rand() % 20;
    cars[i].direction = rand() % 4;
    cars[i].speed = rand() % 5;
  }

  while (1) {
    move_cars();
    draw_road();
    sleep(1);
  }

  return 0;
}