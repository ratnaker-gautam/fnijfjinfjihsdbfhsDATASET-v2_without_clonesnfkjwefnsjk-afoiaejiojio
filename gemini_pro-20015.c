//GEMINI-pro DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 25

typedef struct {
  int x, y;
  char c;
} Entity;

int main() {
  srand(time(NULL));

  Entity player = {WIDTH / 2, HEIGHT / 2, '@'};
  Entity enemies[10];
  for (int i = 0; i < 10; i++) {
    enemies[i].x = rand() % WIDTH;
    enemies[i].y = rand() % HEIGHT;
    enemies[i].c = 'E';
  }

  char level[HEIGHT][WIDTH];
  for (int y = 0; y < HEIGHT; y++) {
    for (int x = 0; x < WIDTH; x++) {
      level[y][x] = (rand() % 10) ? '#' : '.';
    }
  }

  while (1) {
    // Update player position
    char ch = getchar();
    switch (ch) {
      case 'w':
        player.y--;
        break;
      case 'a':
        player.x--;
        break;
      case 's':
        player.y++;
        break;
      case 'd':
        player.x++;
        break;
      case 'q':
        return 0;
    }

    // Move enemies
    for (int i = 0; i < 10; i++) {
      int dx = player.x - enemies[i].x;
      int dy = player.y - enemies[i].y;
      if (abs(dx) + abs(dy) <= 1) {
        enemies[i].x = player.x;
        enemies[i].y = player.y;
      } else {
        enemies[i].x += dx / abs(dx);
        enemies[i].y += dy / abs(dy);
      }
    }

    // Check for collisions
    for (int i = 0; i < 10; i++) {
      if (enemies[i].x == player.x && enemies[i].y == player.y) {
        printf("You lose!\n");
        return 0;
      }
    }

    // Draw the level
    for (int y = 0; y < HEIGHT; y++) {
      for (int x = 0; x < WIDTH; x++) {
        if (player.x == x && player.y == y) {
          printf("@");
        } else if (level[y][x] == '#') {
          printf("#");
        } else {
          printf(".");
        }
      }
      printf("\n");
    }
  }

  return 0;
}