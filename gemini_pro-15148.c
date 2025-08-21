//GEMINI-pro DATASET v1.0 Category: Drone Remote Control ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define DRONE_MAX_SPEED 100
#define DRONE_MAX_ALTITUDE 1000

typedef struct {
  int x;
  int y;
  int z;
} DronePosition;

typedef struct {
  int speed;
  int altitude;
  DronePosition position;
} DroneState;

void printDroneState(DroneState *state) {
  printf("Drone state:\n");
  printf("  Speed: %d\n", state->speed);
  printf("  Altitude: %d\n", state->altitude);
  printf("  Position: (%d, %d, %d)\n", state->position.x, state->position.y, state->position.z);
}

void updateDroneState(DroneState *state, int command) {
  switch (command) {
    case 'w':
      state->speed += 10;
      if (state->speed > DRONE_MAX_SPEED) {
        state->speed = DRONE_MAX_SPEED;
      }
      break;
    case 's':
      state->speed -= 10;
      if (state->speed < 0) {
        state->speed = 0;
      }
      break;
    case 'a':
      state->position.x -= 10;
      break;
    case 'd':
      state->position.x += 10;
      break;
    case 'q':
      state->position.y -= 10;
      break;
    case 'e':
      state->position.y += 10;
      break;
    case 'z':
      state->altitude -= 10;
      if (state->altitude < 0) {
        state->altitude = 0;
      }
      break;
    case 'c':
      state->altitude += 10;
      if (state->altitude > DRONE_MAX_ALTITUDE) {
        state->altitude = DRONE_MAX_ALTITUDE;
      }
      break;
  }
}

int main() {
  DroneState state;
  state.speed = 0;
  state.altitude = 0;
  state.position.x = 0;
  state.position.y = 0;
  state.position.z = 0;

  char command;
  while ((command = getchar()) != 'q') {
    updateDroneState(&state, command);
    printDroneState(&state);
  }

  return 0;
}