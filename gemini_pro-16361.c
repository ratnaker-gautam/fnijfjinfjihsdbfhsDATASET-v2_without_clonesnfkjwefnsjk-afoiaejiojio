//GEMINI-pro DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: peaceful
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 25
#define MAX_ROOMS 10

typedef struct {
  int x, y, w, h;
} Rect;

typedef struct {
  Rect rect;
  int n_doors;
  int doors[4]; // N, E, S, W
} Room;

Room rooms[MAX_ROOMS];
int n_rooms = 0;
char map[HEIGHT][WIDTH];

void init_map() {
  for (int y = 0; y < HEIGHT; y++) {
    for (int x = 0; x < WIDTH; x++) {
      map[y][x] = '#';
    }
  }
}

void create_room(int x, int y, int w, int h) {
  Room room = {{x, y, w, h}, 0, {0, 0, 0, 0}};
  rooms[n_rooms++] = room;
}

void carve_room(Room room) {
  for (int y = room.rect.y + 1; y < room.rect.y + room.rect.h - 1; y++) {
    for (int x = room.rect.x + 1; x < room.rect.x + room.rect.w - 1; x++) {
      map[y][x] = '.';
    }
  }
}

void connect_rooms(Room room1, Room room2) {
  int x1 = room1.rect.x + room1.rect.w / 2;
  int y1 = room1.rect.y + room1.rect.h / 2;
  int x2 = room2.rect.x + room2.rect.w / 2;
  int y2 = room2.rect.y + room2.rect.h / 2;
  if (x1 == x2) {
    if (y1 < y2) { // room1 is above room2
      for (int y = y1; y <= y2; y++) {
        map[y][x1] = '.';
      }
    } else { // room1 is below room2
      for (int y = y2; y <= y1; y++) {
        map[y][x1] = '.';
      }
    }
  } else if (y1 == y2) {
    if (x1 < x2) { // room1 is left of room2
      for (int x = x1; x <= x2; x++) {
        map[y1][x] = '.';
      }
    } else { // room1 is right of room2
      for (int x = x2; x <= x1; x++) {
        map[y1][x] = '.';
      }
    }
  }
}

void generate_map() {
  init_map();
  for (int i = 0; i < MAX_ROOMS; i++) {
    int w = rand() % 10 + 5;
    int h = rand() % 10 + 5;
    int x = rand() % (WIDTH - w);
    int y = rand() % (HEIGHT - h);
    create_room(x, y, w, h);
  }
  for (int i = 0; i < n_rooms; i++) {
    carve_room(rooms[i]);
  }
  for (int i = 0; i < n_rooms - 1; i++) {
    connect_rooms(rooms[i], rooms[i + 1]);
  }
}

void print_map() {
  for (int y = 0; y < HEIGHT; y++) {
    for (int x = 0; x < WIDTH; x++) {
      printf("%c", map[y][x]);
    }
    printf("\n");
  }
}

int main() {
  srand(time(NULL));
  generate_map();
  print_map();
  return 0;
}