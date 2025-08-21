//GEMINI-pro DATASET v1.0 Category: Drone Remote Control ; Style: surrealist
#include <stdlib.h>
#include <stdio.h>
#include <time.h>

#define DRONE_MAX_SPEED 100.0
#define DRONE_MAX_ALTITUDE 1000.0
#define DRONE_MAX_TILT 45.0

typedef struct {
  double speed;
  double altitude;
  double tilt;
} DroneState;

void drone_init(DroneState *drone) {
  drone->speed = 0.0;
  drone->altitude = 0.0;
  drone->tilt = 0.0;
}

void drone_update(DroneState *drone, double dt) {
  drone->speed += (rand() % 20) - 10.0;
  if (drone->speed < 0.0) drone->speed = 0.0;
  if (drone->speed > DRONE_MAX_SPEED) drone->speed = DRONE_MAX_SPEED;

  drone->altitude += (rand() % 20) - 10.0;
  if (drone->altitude < 0.0) drone->altitude = 0.0;
  if (drone->altitude > DRONE_MAX_ALTITUDE) drone->altitude = DRONE_MAX_ALTITUDE;

  drone->tilt += (rand() % 20) - 10.0;
  if (drone->tilt < 0.0) drone->tilt = 0.0;
  if (drone->tilt > DRONE_MAX_TILT) drone->tilt = DRONE_MAX_TILT;
}

void drone_print(DroneState *drone) {
  printf("Speed: %.2f m/s\n", drone->speed);
  printf("Altitude: %.2f m\n", drone->altitude);
  printf("Tilt: %.2f degrees\n", drone->tilt);
}

int main() {
  srand(time(NULL));

  DroneState drone;
  drone_init(&drone);

  for (int i = 0; i < 100; i++) {
    drone_update(&drone, 0.1);
    drone_print(&drone);
  }

  return 0;
}