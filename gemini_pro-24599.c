//GEMINI-pro DATASET v1.0 Category: Maze Route Finder ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

// Let's give our maze a catchy name, shall we?
#define MAZE_NAME "The Labyrinth of Mystery"

// Now, how big is this maze going to be?
#define MAZE_HEIGHT 10
#define MAZE_WIDTH 15

// Time to set up the walls of our magnificent maze!
char maze[MAZE_HEIGHT][MAZE_WIDTH] = {
  {"########################"},
  {"#                       #"},
  {"#   #   #   #   #   #   #"},
  {"#   #   #   #   #   #   #"},
  {"#   #   #   #   #   #   #"},
  {"#   #   #   #   #   #   #"},
  {"#   #   #   #   #   #   #"},
  {"#   #   #   #   #   #   #"},
  {"#   #   #   #   #   #   #"},
  {"########################"}
};

// And here comes our brave adventurer, ready to conquer the maze!
typedef struct {
  int x;
  int y;
} Coordinates;

// Where does our hero start his epic journey?
#define START_X 1
#define START_Y 1

// Has our hero reached the glorious end?
bool victoryAchieved = false;

// Let's give our explorer a helping hand and show them where they are.
void printMaze(Coordinates currentPosition) {
  printf("\nCurrent Position: (%d, %d)\n", currentPosition.x, currentPosition.y);
  for (int i = 0; i < MAZE_HEIGHT; i++) {
    for (int j = 0; j < MAZE_WIDTH; j++) {
      if (currentPosition.x == i && currentPosition.y == j) {
        printf("@"); // Here's our hero, proudly standing in the maze.
      } else {
        printf("%c", maze[i][j]);
      }
    }
    printf("\n");
  }
  printf("\n");
}

// Is there a clear path ahead?
bool canMove(Coordinates currentPosition, char direction) {
  switch (direction) {
    case 'N':
      return maze[currentPosition.x - 1][currentPosition.y] != '#';
    case 'S':
      return maze[currentPosition.x + 1][currentPosition.y] != '#';
    case 'W':
      return maze[currentPosition.x][currentPosition.y - 1] != '#';
    case 'E':
      return maze[currentPosition.x][currentPosition.y + 1] != '#';
  }
  return false;
}

// Let's guide our hero through the maze!
Coordinates move(Coordinates currentPosition, char direction) {
  switch (direction) {
    case 'N':
      currentPosition.x--;
      break;
    case 'S':
      currentPosition.x++;
      break;
    case 'W':
      currentPosition.y--;
      break;
    case 'E':
      currentPosition.y++;
      break;
  }
  return currentPosition;
}

// Is this the glorious end our hero has been longing for?
bool isVictory(Coordinates currentPosition) {
  return currentPosition.x == MAZE_HEIGHT - 2 && currentPosition.y == MAZE_WIDTH - 2;
}

// Time to cheer for our hero's triumph!
void celebrateVictory() {
  printf("\n########################################################\n");
  printf("**CONGRATULATIONS!** You have conquered %s!\n", MAZE_NAME);
  printf("########################################################\n\n");
  victoryAchieved = true;
}

int main() {
  // Let's get our hero ready for the challenge!
  Coordinates currentPosition = {START_X, START_Y};

  // Are we ready to witness the start of this epic adventure?
  printf("Welcome to %s! Are you ready to guide our hero through this treacherous maze?\n", MAZE_NAME);

  // Let's give our hero a tour of the maze...step by step!
  while (!victoryAchieved) {
    // Show our hero where they stand in this grand maze.
    printMaze(currentPosition);

    // Which direction shall our hero conquer next?
    char direction;
    printf("Enter a direction (N, S, W, E): ");
    scanf(" %c", &direction);

    // Can our hero take that step?
    if (canMove(currentPosition, direction)) {
      // Move our hero forward!
      currentPosition = move(currentPosition, direction);
    } else {
      // Oh no! Our hero hit a dead end.
      printf("Oops! You can't go that way.\n");
    }

    // Has our hero reached the end of their journey?
    if (isVictory(currentPosition)) {
      // Hurray! Our hero has emerged victorious!
      celebrateVictory();
    }
  }

  return 0;
}