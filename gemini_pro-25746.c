//GEMINI-pro DATASET v1.0 Category: Drone Remote Control ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define UP 1
#define DOWN 2
#define LEFT 3
#define RIGHT 4
#define HOVER 0

typedef struct {
  int x;
  int y;
  int z;
} Position;

typedef struct {
  int roll;
  int pitch;
  int yaw;
} Rotation;

typedef struct {
  Position position;
  Rotation rotation;
} Drone;

void initialize_drone(Drone *drone) {
  drone->position.x = 0;
  drone->position.y = 0;
  drone->position.z = 0;

  drone->rotation.roll = 0;
  drone->rotation.pitch = 0;
  drone->rotation.yaw = 0;
}

void print_drone_status(Drone *drone) {
  printf("Position: (%d, %d, %d)\n", drone->position.x, drone->position.y, drone->position.z);
  printf("Rotation: (%d, %d, %d)\n", drone->rotation.roll, drone->rotation.pitch, drone->rotation.yaw);
}

void move_drone(Drone *drone, int direction) {
  switch (direction) {
    case UP:
      drone->position.z++;
      break;
    case DOWN:
      drone->position.z--;
      break;
    case LEFT:
      drone->position.x--;
      break;
    case RIGHT:
      drone->position.x++;
      break;
    case HOVER:
      break;
  }
}

void rotate_drone(Drone *drone, int direction) {
  switch (direction) {
    case UP:
      drone->rotation.pitch++;
      break;
    case DOWN:
      drone->rotation.pitch--;
      break;
    case LEFT:
      drone->rotation.yaw--;
      break;
    case RIGHT:
      drone->rotation.yaw++;
      break;
  }
}

int main() {
  srand(time(NULL));

  Drone drone;
  initialize_drone(&drone);

  printf("Initialized drone at:\n");
  print_drone_status(&drone);

  // Simulate random drone movements
  for (int i = 0; i < 100; i++) {
    int direction = rand() % 5;
    move_drone(&drone, direction);

    if (rand() % 2 == 0) {
      int rotation = rand() % 4;
      rotate_drone(&drone, rotation);
    }

    print_drone_status(&drone);
  }

  return 0;
}