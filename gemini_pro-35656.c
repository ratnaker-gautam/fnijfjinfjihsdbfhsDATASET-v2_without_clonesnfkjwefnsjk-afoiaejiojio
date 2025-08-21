//GEMINI-pro DATASET v1.0 Category: Pathfinding algorithms ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>

#define FLOOR_SIZE 10
#define MAX_STEPS 100
#define PLAYER_LOC(x, y) (x + y * FLOOR_SIZE)

typedef struct {
  int x, y;
} position;

int floor[FLOOR_SIZE][FLOOR_SIZE] = {
    {1, 1, 1, 1, 1, 1, 1, 1, 1, 1},
    {1, 1, 0, 1, 1, 1, 0, 1, 1, 1},
    {1, 1, 0, 1, 1, 1, 0, 1, 1, 1},
    {1, 1, 0, 1, 0, 1, 1, 1, 1, 1},
    {1, 1, 0, 1, 0, 1, 0, 1, 1, 1},
    {1, 1, 0, 1, 0, 1, 0, 1, 1, 1},
    {1, 1, 0, 1, 1, 1, 0, 1, 1, 1},
    {1, 1, 0, 1, 1, 1, 0, 1, 1, 1},
    {1, 1, 0, 1, 0, 1, 0, 1, 1, 1},
    {1, 1, 0, 1, 0, 1, 1, 1, 1, 1},
};

position goalLoc, playerLoc;

void printFloor() {
  for (int i = 0; i < FLOOR_SIZE; i++) {
    for (int j = 0; j < FLOOR_SIZE; j++) {
      if (PLAYER_LOC(j, i) == PLAYER_LOC(playerLoc.x, playerLoc.y))
        printf("P");
      else if (PLAYER_LOC(j, i) == PLAYER_LOC(goalLoc.x, goalLoc.y))
        printf("G");
      else
        printf("%d", floor[i][j]);
      printf(" ");
    }
    printf("\n");
  }
}

int isReachable(position loc) {
  return loc.x >= 0 && loc.x < FLOOR_SIZE && loc.y >= 0 && loc.y < FLOOR_SIZE &&
         floor[loc.y][loc.x] == 1;
}

position path[MAX_STEPS];
int pathLength = 0;

void resetPath() {
  for (int i = 0; i < MAX_STEPS; i++) {
    path[i].x = -1;
    path[i].y = -1;
  }
  pathLength = 0;
}

void findPath() {
  resetPath();

  path[0] = playerLoc;
  pathLength++;

  while (!isReachable(goalLoc)) {

    position nextLoc;

    // Check right
    nextLoc.x = playerLoc.x + 1;
    nextLoc.y = playerLoc.y;
    if (isReachable(nextLoc) && (PLAYER_LOC(nextLoc.x, nextLoc.y) != PLAYER_LOC(-1, -1))) {
      path[pathLength] = nextLoc;
      pathLength++;
      playerLoc = nextLoc;
      continue;
    }

    // Check left
    nextLoc.x = playerLoc.x - 1;
    nextLoc.y = playerLoc.y;
    if (isReachable(nextLoc) && (PLAYER_LOC(nextLoc.x, nextLoc.y) != PLAYER_LOC(-1, -1))) {
      path[pathLength] = nextLoc;
      pathLength++;
      playerLoc = nextLoc;
      continue;
    }

    // Check down
    nextLoc.x = playerLoc.x;
    nextLoc.y = playerLoc.y + 1;
    if (isReachable(nextLoc) && (PLAYER_LOC(nextLoc.x, nextLoc.y) != PLAYER_LOC(-1, -1))) {
      path[pathLength] = nextLoc;
      pathLength++;
      playerLoc = nextLoc;
      continue;
    }

    // Check up
    nextLoc.x = playerLoc.x;
    nextLoc.y = playerLoc.y - 1;
    if (isReachable(nextLoc) && (PLAYER_LOC(nextLoc.x, nextLoc.y) != PLAYER_LOC(-1, -1))) {
      path[pathLength] = nextLoc;
      pathLength++;
      playerLoc = nextLoc;
      continue;
    }

    // If no next move is possible, we have reached a dead end
    break;
  }
}

int main() {

  // Set player and goal locations
  playerLoc.x = 1;
  playerLoc.y = 1;

  goalLoc.x = 8;
  goalLoc.y = 8;

  // Find the path
  findPath();

  // Print the floor with the path
  printFloor();

  // Print the path
  printf("Path:\n");
  for (int i = 0; i < pathLength; i++) {
    printf("(%d, %d)\n", path[i].x, path[i].y);
  }

  return 0;
}