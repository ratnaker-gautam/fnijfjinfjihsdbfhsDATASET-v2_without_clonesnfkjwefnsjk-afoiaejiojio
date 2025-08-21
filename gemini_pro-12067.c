//GEMINI-pro DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 25

int map[WIDTH][HEIGHT];

typedef struct {
  int x, y;
  char symbol;
} Entity;

Entity player;
Entity enemies[10];

void generate_map() {
  for (int i = 0; i < WIDTH; i++) {
    for (int j = 0; j < HEIGHT; j++) {
      if (rand() % 100 < 20) {
        map[i][j] = 1; // Wall
      } else {
        map[i][j] = 0; // Floor
      }
    }
  }
}

void place_player() {
  player.x = WIDTH / 2;
  player.y = HEIGHT / 2;
}

void place_enemies() {
  for (int i = 0; i < 10; i++) {
    enemies[i].x = rand() % WIDTH;
    enemies[i].y = rand() % HEIGHT;
    enemies[i].symbol = 'E';
  }
}

void draw_map() {
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      if (map[j][i] == 1) {
        printf("#");
      } else if (j == player.x && i == player.y) {
        printf("@");
      } else if (j == enemies[0].x && i == enemies[0].y) {
        printf("%c", enemies[0].symbol);
      } else {
        printf(".");
      }
    }
    printf("\n");
  }
}

int main() {
  srand(time(NULL));
  generate_map();
  place_player();
  place_enemies();
  draw_map();
  return 0;
}