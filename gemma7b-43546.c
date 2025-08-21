//Gemma-7B DATASET v1.0 Category: Drone Remote Control ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CHAR 256

typedef struct Drone {
  int x, y, z;
  char direction;
  int battery_level;
} Drone;

void move_drone(Drone *drone) {
  switch (drone->direction) {
    case 'f':
      drone->x++;
      break;
    case 'b':
      drone->x--;
      break;
    case 'r':
      drone->y++;
      break;
    case 'l':
      drone->y--;
      break;
    case 'u':
      drone->z++;
      break;
    case 'd':
      drone->z--;
      break;
  }
  drone->battery_level--;
}

int main() {
  Drone drone;
  drone.x = 0;
  drone.y = 0;
  drone.z = 0;
  drone.direction = 'f';
  drone.battery_level = 100;

  while (drone.battery_level > 0) {
    move_drone(&drone);
  }

  printf("Battery level: %d%%", drone.battery_level);

  return 0;
}