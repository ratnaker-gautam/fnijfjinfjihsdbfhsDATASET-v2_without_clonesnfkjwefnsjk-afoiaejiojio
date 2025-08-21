//GEMINI-pro DATASET v1.0 Category: Procedurally Generated Maze ; Style: single-threaded
#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <time.h>

#define MAZE_WIDTH 50
#define MAZE_HEIGHT 50
#define ROOM_MIN_SIZE 5
#define ROOM_MAX_SIZE 10
#define MAX_ROOMS 20

struct Room {
  int x1;
  int y1;
  int x2;
  int y2;
};

struct Maze {
  char grid[MAZE_WIDTH][MAZE_HEIGHT];
  int numRooms;
  struct Room rooms[MAX_ROOMS];
};

bool isSafe(struct Maze* maze, int x, int y) {
  return (x >= 0 && x < MAZE_WIDTH && y >= 0 && y < MAZE_HEIGHT && maze->grid[x][y] == ' ');
}

struct Room generateRoom(int minSize, int maxSize) {
  int width = (rand() % (maxSize - minSize + 1)) + minSize;
  int height = (rand() % (maxSize - minSize + 1)) + minSize;
  int x = (rand() % (MAZE_WIDTH - width)) + 1;
  int y = (rand() % (MAZE_HEIGHT - height)) + 1;

  struct Room room;
  room.x1 = x;
  room.y1 = y;
  room.x2 = x + width - 1;
  room.y2 = y + height - 1;
  return room;
}

bool intersects(struct Room room1, struct Room room2) {
  return (room1.x1 <= room2.x2 && room1.x2 >= room2.x1 && room1.y1 <= room2.y2 && room1.y2 >= room2.y1);
}

void placeRoom(struct Maze* maze, struct Room room) {
  for (int i = room.x1; i <= room.x2; i++) {
    for (int j = room.y1; j <= room.y2; j++) {
      maze->grid[i][j] = '.';
    }
  }
  maze->rooms[maze->numRooms++] = room;
}

void generateMaze(struct Maze* maze) {
  for (int i = 0; i < MAZE_WIDTH; i++) {
    for (int j = 0; j < MAZE_HEIGHT; j++) {
      maze->grid[i][j] = '#';
    }
  }

  int numRooms = (rand() % (MAX_ROOMS - 1)) + 2;
  for (int i = 0; i < numRooms; i++) {
    struct Room room = generateRoom(ROOM_MIN_SIZE, ROOM_MAX_SIZE);
    bool validRoom = true;
    for (int j = 0; j < maze->numRooms && validRoom; j++) {
      if (intersects(room, maze->rooms[j])) {
        validRoom = false;
      }
    }
    if (validRoom) {
      placeRoom(maze, room);
    }
  }

  for (int i = 0; i < maze->numRooms; i++) {
    struct Room room1 = maze->rooms[i];
    for (int j = i + 1; j < maze->numRooms; j++) {
      struct Room room2 = maze->rooms[j];
      if (intersects(room1, room2)) {
        int x1 = (room1.x1 + room1.x2) / 2;
        int y1 = (room1.y1 + room1.y2) / 2;
        int x2 = (room2.x1 + room2.x2) / 2;
        int y2 = (room2.y1 + room2.y2) / 2;
        if (isSafe(maze, x1, y1)) {
          maze->grid[x1][y1] = ' ';
          if (isSafe(maze, x2, y2)) {
            maze->grid[x2][y2] = ' ';
          }
        }
      }
    }
  }
}

void printMaze(struct Maze* maze) {
  for (int i = 0; i < MAZE_WIDTH; i++) {
    for (int j = 0; j < MAZE_HEIGHT; j++) {
      printf("%c", maze->grid[i][j]);
    }
    printf("\n");
  }
}

int main() {
  srand(time(0));
  struct Maze maze;
  generateMaze(&maze);
  printMaze(&maze);
  return 0;
}