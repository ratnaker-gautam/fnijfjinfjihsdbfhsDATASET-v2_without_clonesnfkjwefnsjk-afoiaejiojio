//GEMINI-pro DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define DUNGEON_WIDTH 80
#define DUNGEON_HEIGHT 24

enum { WALL, FLOOR, DOOR };

struct Room
{
  int x, y, w, h;
};

void drawDungeon(int dungeon[DUNGEON_HEIGHT][DUNGEON_WIDTH])
{
  for (int y = 0; y < DUNGEON_HEIGHT; y++)
  {
    for (int x = 0; x < DUNGEON_WIDTH; x++)
    {
      switch (dungeon[y][x])
      {
      case WALL:
        printf("#");
        break;
      case FLOOR:
        printf(".");
        break;
      case DOOR:
        printf("+");
        break;
      }
    }
    printf("\n");
  }
}

void placeRooms(int dungeon[DUNGEON_HEIGHT][DUNGEON_WIDTH], int numRooms)
{
  for (int i = 0; i < numRooms; i++)
  {
    struct Room room;
    room.w = rand() % 10 + 3;
    room.h = rand() % 10 + 3;
    room.x = rand() % (DUNGEON_WIDTH - room.w);
    room.y = rand() % (DUNGEON_HEIGHT - room.h);

    for (int y = room.y; y < room.y + room.h; y++)
    {
      for (int x = room.x; x < room.x + room.w; x++)
      {
        dungeon[y][x] = FLOOR;
      }
    }
  }
}

void generateDungeon(int dungeon[DUNGEON_HEIGHT][DUNGEON_WIDTH])
{
  for (int y = 0; y < DUNGEON_HEIGHT; y++)
  {
    for (int x = 0; x < DUNGEON_WIDTH; x++)
    {
      dungeon[y][x] = WALL;
    }
  }

  placeRooms(dungeon, 10);

  for (int i = 0; i < 100; i++)
  {
    int x = rand() % DUNGEON_WIDTH;
    int y = rand() % DUNGEON_HEIGHT;

    if (dungeon[y][x] == FLOOR)
    {
      dungeon[y][x] = DOOR;
    }
  }
}

int main()
{
  srand(time(NULL));

  int dungeon[DUNGEON_HEIGHT][DUNGEON_WIDTH];

  generateDungeon(dungeon);

  drawDungeon(dungeon);

  return 0;
}