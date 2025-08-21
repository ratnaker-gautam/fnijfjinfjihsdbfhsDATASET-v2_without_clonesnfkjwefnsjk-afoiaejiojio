//Gemma-7B DATASET v1.0 Category: Pac-Man Game Clone ; Style: surprised
#include <stdio.h>
#include <stdlib.h>

#define MAP_SIZE 20

typedef struct Pacman {
  int x, y;
  char direction;
} Pacman;

Pacman pacman;

void draw_map() {
  for (int y = 0; y < MAP_SIZE; y++) {
    for (int x = 0; x < MAP_SIZE; x++) {
      if (x == pacman.x && y == pacman.y) {
        printf("O ");
      } else if (x == 0 || y == 0) {
        printf("X ");
      } else {
        printf("  ");
      }
    }
    printf("\n");
  }
}

void move_pacman() {
  switch (pacman.direction) {
    case 'w':
      pacman.y--;
      break;
    case 'a':
      pacman.x--;
      break;
    case 's':
      pacman.y++;
      break;
    case 'd':
      pacman.x++;
      break;
  }
}

void handle_input() {
  char input;
  scanf("%c", &input);
  switch (input) {
    case 'w':
      pacman.direction = 'w';
      break;
    case 'a':
      pacman.direction = 'a';
      break;
    case 's':
      pacman.direction = 's';
      break;
    case 'd':
      pacman.direction = 'd';
      break;
  }
}

int main() {
  pacman.x = 5;
  pacman.y = 5;
  pacman.direction = 'w';

  while (1) {
    draw_map();
    move_pacman();
    handle_input();
  }

  return 0;
}