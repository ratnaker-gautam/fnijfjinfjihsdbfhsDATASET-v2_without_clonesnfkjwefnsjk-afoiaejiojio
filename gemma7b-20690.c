//Gemma-7B DATASET v1.0 Category: Pac-Man Game Clone ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAP_SIZE 20
#define PACMAN_SIZE 5

typedef struct Pacman
{
  int x;
  int y;
  int direction;
} Pacman;

Pacman pacman;

void draw_map()
{
  for (int y = 0; y < MAP_SIZE; y++)
  {
    for (int x = 0; x < MAP_SIZE; x++)
    {
      if (x == pacman.x && y == pacman.y)
      {
        printf("P");
      }
      else if (x == 0 || x == MAP_SIZE - 1)
      {
        printf("x");
      }
      else if (y == 0 || y == MAP_SIZE - 1)
      {
        printf("y");
      }
      else
      {
        printf(".");
      }
    }
    printf("\n");
  }
}

void move_pacman()
{
  switch (pacman.direction)
  {
    case 0:
      pacman.x--;
      break;
    case 1:
      pacman.x++;
      break;
    case 2:
      pacman.y--;
      break;
    case 3:
      pacman.y++;
      break;
  }

  if (pacman.x < 0 || pacman.x >= MAP_SIZE - PACMAN_SIZE)
  {
    pacman.direction = (pacman.direction + 1) % 4;
  }
  if (pacman.y < 0 || pacman.y >= MAP_SIZE - PACMAN_SIZE)
  {
    pacman.direction = (pacman.direction + 1) % 4;
  }
}

int main()
{
  pacman.x = MAP_SIZE / 2;
  pacman.y = MAP_SIZE / 2;
  pacman.direction = 0;

  while (1)
  {
    draw_map();
    move_pacman();

    sleep(1);
  }

  return 0;
}