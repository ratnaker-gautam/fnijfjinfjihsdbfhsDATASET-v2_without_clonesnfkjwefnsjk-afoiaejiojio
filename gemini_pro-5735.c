//GEMINI-pro DATASET v1.0 Category: Drone Remote Control ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>
#define DRONE_MAX_SPEED 100
#define DRONE_MIN_SPEED 0
#define DRONE_MAX_HEIGHT 1000
#define DRONE_MIN_HEIGHT 0
#define DRONE_MAX_DISTANCE 10000
#define DRONE_MIN_DISTANCE 0

typedef struct {
  int speed;
  int height;
  int distance;
} drone_state;

void drone_init(drone_state *drone) {
  drone->speed = DRONE_MIN_SPEED;
  drone->height = DRONE_MIN_HEIGHT;
  drone->distance = DRONE_MIN_DISTANCE;
}

void drone_update(drone_state *drone, int command) {
  switch (command) {
    case 'w':
      drone->speed++;
      break;
    case 's':
      drone->speed--;
      break;
    case 'a':
      drone->height++;
      break;
    case 'd':
      drone->height--;
      break;
    case 'q':
      drone->distance++;
      break;
    case 'e':
      drone->distance--;
      break;
  }

  if (drone->speed > DRONE_MAX_SPEED) {
    drone->speed = DRONE_MAX_SPEED;
  } else if (drone->speed < DRONE_MIN_SPEED) {
    drone->speed = DRONE_MIN_SPEED;
  }

  if (drone->height > DRONE_MAX_HEIGHT) {
    drone->height = DRONE_MAX_HEIGHT;
  } else if (drone->height < DRONE_MIN_HEIGHT) {
    drone->height = DRONE_MIN_HEIGHT;
  }

  if (drone->distance > DRONE_MAX_DISTANCE) {
    drone->distance = DRONE_MAX_DISTANCE;
  } else if (drone->distance < DRONE_MIN_DISTANCE) {
    drone->distance = DRONE_MIN_DISTANCE;
  }
}

void drone_print(drone_state *drone) {
  printf("Speed: %d\n", drone->speed);
  printf("Height: %d\n", drone->height);
  printf("Distance: %d\n", drone->distance);
}

int main() {
  drone_state drone;
  char command;

  srand(time(NULL));

  drone_init(&drone);

  while (1) {
    command = getchar();

    drone_update(&drone, command);

    drone_print(&drone);

    usleep(100000);
  }

  return 0;
}