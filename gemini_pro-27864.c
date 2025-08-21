//GEMINI-pro DATASET v1.0 Category: Traffic Flow Simulation ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_CARS 100
#define ROAD_LENGTH 1000
#define MAX_SPEED 100

struct car {
  int position;
  int speed;
};

struct road {
  struct car cars[NUM_CARS];
};

void init_road(struct road *road) {
  for (int i = 0; i < NUM_CARS; i++) {
    road->cars[i].position = rand() % ROAD_LENGTH;
    road->cars[i].speed = rand() % MAX_SPEED;
  }
}

void update_road(struct road *road) {
  for (int i = 0; i < NUM_CARS; i++) {
    road->cars[i].position += road->cars[i].speed;
    if (road->cars[i].position >= ROAD_LENGTH) {
      road->cars[i].position = 0;
    }
    if (road->cars[i].position <= 0) {
      road->cars[i].position = ROAD_LENGTH - 1;
    }
    for (int j = i + 1; j < NUM_CARS; j++) {
      if (road->cars[i].position == road->cars[j].position) {
        road->cars[i].speed = 0;
        road->cars[j].speed = 0;
      }
    }
  }
}

void display_road(struct road *road) {
  for (int i = 0; i < NUM_CARS; i++) {
    printf("%d ", road->cars[i].position);
  }
  printf("\n");
}

int main() {
  srand(time(NULL));

  struct road road;
  init_road(&road);

  for (int i = 0; i < 1000; i++) {
    update_road(&road);
    display_road(&road);
  }

  return 0;
}