//GEMINI-pro DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 25
#define NUM_ROOMS 10

typedef struct {
  int x, y;
} Point;

typedef struct {
  Point pos;
  int width, height;
} Room;

void init_dungeon(Room *rooms, int num_rooms) {
  int i;

  srand(time(NULL));

  for (i = 0; i < num_rooms; i++) {
    rooms[i].pos.x = rand() % WIDTH;
    rooms[i].pos.y = rand() % HEIGHT;
    rooms[i].width = 1 + rand() % 10;
    rooms[i].height = 1 + rand() % 10;
  }
}

void print_dungeon(Room *rooms, int num_rooms) {
  int i, j;

  for (i = 0; i < HEIGHT; i++) {
    for (j = 0; j < WIDTH; j++) {
      int found = 0;
      for (int k = 0; k < num_rooms; k++) {
        if (j >= rooms[k].pos.x && j < rooms[k].pos.x + rooms[k].width &&
            i >= rooms[k].pos.y && i < rooms[k].pos.y + rooms[k].height) {
          printf("#");
          found = 1;
          break;
        }
      }
      if (!found) {
        printf(".");
      }
    }
    printf("\n");
  }
}

int main() {
  Room rooms[NUM_ROOMS];

  init_dungeon(rooms, NUM_ROOMS);
  print_dungeon(rooms, NUM_ROOMS);

  return 0;
}