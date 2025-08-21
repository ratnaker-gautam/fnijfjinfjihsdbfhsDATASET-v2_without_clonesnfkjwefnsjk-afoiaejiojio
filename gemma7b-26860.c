//Gemma-7B DATASET v1.0 Category: Procedurally Generated Maze ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAZE_WIDTH 10
#define MAZE_HEIGHT 10

#define WALL_CHAR '#'
#define EMPTY_CHAR '.'
#define PLAYER_CHAR 'P'

#define MAX_ROOMS 5

typedef struct Room {
  int x, y;
  struct Room* next;
} Room;

Room* createRoom(int x, int y) {
  Room* newRoom = malloc(sizeof(Room));
  newRoom->x = x;
  newRoom->y = y;
  newRoom->next = NULL;
  return newRoom;
}

void generateMaze(int seed) {
  srand(seed);
  int maze[MAZE_WIDTH][MAZE_HEIGHT];
  for (int x = 0; x < MAZE_WIDTH; x++) {
    for (int y = 0; y < MAZE_HEIGHT; y++) {
      maze[x][y] = EMPTY_CHAR;
    }
  }

  int numRooms = rand() % MAX_ROOMS;
  for (int i = 0; i < numRooms; i++) {
    int x = rand() % MAZE_WIDTH;
    int y = rand() % MAZE_HEIGHT;
    maze[x][y] = PLAYER_CHAR;
  }

  for (int x = 0; x < MAZE_WIDTH; x++) {
    for (int y = 0; y < MAZE_HEIGHT; y++) {
      printf("%c ", maze[x][y]);
    }
    printf("\n");
  }
}

int main() {
  generateMaze(time(NULL));
  return 0;
}