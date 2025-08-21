//GEMINI-pro DATASET v1.0 Category: Drone Remote Control ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <inttypes.h>
#include <math.h>
#include <time.h>

#define PI 3.14159265
#define MAX_THRUST 100

typedef struct {
  int16_t roll, pitch, yaw, thrust;
} Controls;

typedef struct {
  int16_t x, y, z;
  float orientation;
} Position;

void update_position(Position *pos, Controls *controls, float dt) {
  pos->x += dt * controls->thrust * sin(pos->orientation);
  pos->y += dt * controls->thrust * cos(pos->orientation);
  pos->z += dt * controls->thrust * sin(controls->pitch);
  pos->orientation += dt * controls->yaw * PI / 180;
}

void print_position(Position *pos) {
  printf("Position: (%d, %d, %d)\n", pos->x, pos->y, pos->z);
  printf("Orientation: %.2f deg\n", pos->orientation * 180 / PI);
}

int main() {
  Position pos = {0, 0, 0, 0};
  Controls controls = {0, 0, 0, 0};

  float dt = 0.1;
  int i = 0;

  while (i++ < 100) {
    controls.roll = 10 * sin(i * PI / 180);
    controls.pitch = 10 * cos(i * PI / 180);
    controls.yaw = 5;
    controls.thrust = MAX_THRUST;

    update_position(&pos, &controls, dt);
    print_position(&pos);
  }

  return 0;
}