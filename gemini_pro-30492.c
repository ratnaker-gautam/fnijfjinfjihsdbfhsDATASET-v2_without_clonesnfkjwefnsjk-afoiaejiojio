//GEMINI-pro DATASET v1.0 Category: Drone Remote Control ; Style: Romeo and Juliet
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Drone's Romeo and Juliet constants
#define ROME_X 0
#define ROME_Y 0
#define JULIET_X 10
#define JULIET_Y 10

// Drone's Romeo and Juliet types
typedef struct {
  int x;
  int y;
} Position;

typedef struct {
  Position position;
  bool isRomeo;
} Drone;

// Drone's Romeo and Juliet functions
Position createPosition(int x, int y) {
  Position position = {x, y};
  return position;
}

Drone createDrone(Position position, bool isRomeo) {
  Drone drone = {position, isRomeo};
  return drone;
}

void printPosition(Position position) {
  printf("(%d, %d)\n", position.x, position.y);
}

void printDrone(Drone drone) {
  printf("Drone %s at: ", drone.isRomeo ? "Romeo" : "Juliet");
  printPosition(drone.position);
}

int main() {
  // Initialize Romeo's and Juliet's positions
  Position romeoPosition = createPosition(ROME_X, ROME_Y);
  Position julietPosition = createPosition(JULIET_X, JULIET_Y);

  // Initialize Romeo and Juliet drones
  Drone romeo = createDrone(romeoPosition, true);
  Drone juliet = createDrone(julietPosition, false);

  // Have Romeo and Juliet meet in the middle
  romeo.position.x = (romeo.position.x + juliet.position.x) / 2;
  romeo.position.y = (romeo.position.y + juliet.position.y) / 2;
  juliet.position.x = romeo.position.x;
  juliet.position.y = romeo.position.y;

  // Print the final positions of Romeo and Juliet
  printDrone(romeo);
  printDrone(juliet);

  return 0;
}