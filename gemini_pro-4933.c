//GEMINI-pro DATASET v1.0 Category: Error handling ; Style: inquisitive
// Welcome to the curious world of error handling!

#include <stdio.h>
#include <stdlib.h>

// Error codes for our adventurous journey
enum ErrorCodes {
  MISSION_ACCOMPLISHED,
  OUT_OF_FUEL,
  ENGINE_TROUBLE,
  UNEXPECTED_TURBULENCE
};

// Our custom error handling helper, a trusty guide
void handle_error(int error_code) {
  switch (error_code) {
    case MISSION_ACCOMPLISHED:
      printf("Congratulations, adventurer! You've conquered the skies.\n");
      break;
    case OUT_OF_FUEL:
      printf("Uh-oh, seems like you're running low on cosmic juice. Better refuel!\n");
      break;
    case ENGINE_TROUBLE:
      printf("Houston, we have a problem! Something's not right with our celestial engine.\n");
      break;
    case UNEXPECTED_TURBULENCE:
      printf("Brace for impact! We're hitting a few cosmic speed bumps.\n");
      break;
    default:
      printf("Hmm... It seems we've stumbled upon an unknown territory. Better seek guidance from the mothership.\n");
      break;
  }
}

// Our intrepid spaceship, ready for its celestial expedition
typedef struct {
  int fuel_level;
  int engine_health;
  int altitude;
} Spaceship;

// Constructing our fearless spacecraft
Spaceship voyager = {
  .fuel_level = 100,
  .engine_health = 100,
  .altitude = 0
};

// Time to embark on our thrilling space odyssey!
int main() {
  printf("*** Welcome to the Space Exploration Mission ***\n\n");
  printf("Our valiant spaceship, Voyager, is ready to soar through the uncharted realms.\n");

  int mission_status = MISSION_ACCOMPLISHED;  // Optimistic start, right?

  // Let's fuel up for our celestial adventure
  int fuel_consumption = 20;
  if (voyager.fuel_level - fuel_consumption < 0) {
    mission_status = OUT_OF_FUEL;
  } else {
    voyager.fuel_level -= fuel_consumption;
  }

  // Oh no, engine trouble!
  int engine_damage = 15;
  if (voyager.engine_health - engine_damage < 0) {
    mission_status = ENGINE_TROUBLE;
  } else {
    voyager.engine_health -= engine_damage;
  }

  // Brace for turbulence!
  int turbulence_intensity = 30;
  if (voyager.altitude + turbulence_intensity > 100) {
    mission_status = UNEXPECTED_TURBULENCE;
  } else {
    voyager.altitude += turbulence_intensity;
  }

  // Time to assess our mission's fate
  handle_error(mission_status);

  printf("\n*** Mission Concluded ***\n");
  printf("Voyager's fuel level: %d\n", voyager.fuel_level);
  printf("Voyager's engine health: %d\n", voyager.engine_health);
  printf("Voyager's altitude: %d\n", voyager.altitude);

  return mission_status;
}