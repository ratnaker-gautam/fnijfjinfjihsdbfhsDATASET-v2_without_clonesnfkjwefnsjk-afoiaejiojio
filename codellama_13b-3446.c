//Code Llama-13B DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAP_WIDTH 10
#define MAP_HEIGHT 10
#define MIN_ROOM_SIZE 5
#define MAX_ROOM_SIZE 10
#define MIN_MONSTER_LEVEL 1
#define MAX_MONSTER_LEVEL 10

typedef struct {
  int x;
  int y;
} Coord;

typedef struct {
  int health;
  int level;
} Monster;

typedef struct {
  Coord coord;
  Monster monster;
} Room;

Room map[MAP_HEIGHT][MAP_WIDTH];

void generate_map() {
  srand(time(NULL));
  for (int i = 0; i < MAP_HEIGHT; i++) {
    for (int j = 0; j < MAP_WIDTH; j++) {
      map[i][j].coord.x = j;
      map[i][j].coord.y = i;
      map[i][j].monster.health = rand() % 100;
      map[i][j].monster.level = rand() % (MAX_MONSTER_LEVEL - MIN_MONSTER_LEVEL + 1) + MIN_MONSTER_LEVEL;
    }
  }
}

void print_map() {
  for (int i = 0; i < MAP_HEIGHT; i++) {
    for (int j = 0; j < MAP_WIDTH; j++) {
      printf("%d ", map[i][j].monster.health);
    }
    printf("\n");
  }
}

int main() {
  generate_map();
  print_map();
  return 0;
}