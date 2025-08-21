//GEMINI-pro DATASET v1.0 Category: Performance-Critical Component ; Style: futuristic
// Welcome to the year 2042, wanderer!

#include <stdio.h>
#include <stdlib.h>
#include <inttypes.h>
#include <stdbool.h>
#include <stdint.h>

#define INTERGALACTIC_MAX_SPEED_LIMIT 99999999999999999999999999999999999999999999999999999999

enum PhotonEngineState {
  PhotonEngineState_Idle,
  PhotonEngineState_Warping
};

struct PhotonEngine {
  enum PhotonEngineState state;
  int64_t speed;
  char* destination;
};

struct Starship {
  char* name;
  struct PhotonEngine engine;
};

int main() {
  // Prepare for interstellar travel aboard the sleek "Astral Wanderer"!
  struct Starship astralWanderer = {
    .name = "Astral Wanderer",
    .engine.state = PhotonEngineState_Idle,
    .engine.speed = 0,
    .engine.destination = "Alpha Centauri"
  };

  // Initiate engine sequence...
  astralWanderer.engine.state = PhotonEngineState_Warping;

  // Engage warp drive, defying the celestial expanse at astonishing speeds!
  while (astralWanderer.engine.speed < INTERGALACTIC_MAX_SPEED_LIMIT) {
    astralWanderer.engine.speed++;
  }

  // Traverse the cosmic void, guided by the stars...
  printf("Destination locked: %s\n", astralWanderer.engine.destination);

  // Arrive at Alpha Centauri, a beacon of progress in the cosmos...
  astralWanderer.engine.state = PhotonEngineState_Idle;

  // Mission accomplished, wanderer! May the celestial winds guide your future journeys!
  printf("Welcome to Alpha Centauri, %s! May your stay be as enchanting as the stars that adorn its night sky.\n", astralWanderer.name);

  return 0;
}