//Gemma-7B DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: artistic
#include <stdlib.h>
#include <time.h>

#define MAX_SPEED 20

typedef struct Vehicle {
  int x, y;
  int direction;
  int speed;
} Vehicle;

Vehicle vehicle;

void update_vehicle() {
  switch (vehicle.direction) {
    case 0:
      vehicle.x++;
      break;
    case 1:
      vehicle.y++;
      break;
    case 2:
      vehicle.x--;
      break;
    case 3:
      vehicle.y--;
      break;
  }

  if (vehicle.speed > 0) {
    switch (vehicle.direction) {
      case 0:
        vehicle.x++;
        break;
      case 1:
        vehicle.y++;
        break;
      case 2:
        vehicle.x--;
        break;
      case 3:
        vehicle.y--;
        break;
    }
  }
}

void draw_vehicle() {
  switch (vehicle.direction) {
    case 0:
      printf("->");
      break;
    case 1:
      printf("v");
      break;
    case 2:
      printf("<-");
      break;
    case 3:
      printf("^");
      break;
  }
  printf(" (%d, %d)\n", vehicle.x, vehicle.y);
}

int main() {
  vehicle.x = 0;
  vehicle.y = 0;
  vehicle.direction = 0;
  vehicle.speed = MAX_SPEED;

  srand(time(NULL));

  while (1) {
    update_vehicle();
    draw_vehicle();

    sleep(1);

    if (rand() % 100 == 0) {
      vehicle.direction = (vehicle.direction + 1) % 4;
    }
  }

  return 0;
}