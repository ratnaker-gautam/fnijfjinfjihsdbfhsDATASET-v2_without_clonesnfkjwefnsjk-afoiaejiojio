//Gemma-7B DATASET v1.0 Category: Pac-Man Game Clone ; Style: Cyberpunk
#include <stdlib.h>
#include <stdio.h>
#include <time.h>

#define SCREEN_WIDTH 50
#define SCREEN_HEIGHT 25

#define PACMAN_SIZE 5
#define PACMAN_SPEED 2
#define WALL_SIZE 2

char board[SCREEN_HEIGHT][SCREEN_WIDTH];
int pacman_x = 0;
int pacman_y = 0;
int food_x = 0;
int food_y = 0;
int direction = 0;

void draw_board() {
  system("cls");
  for (int y = 0; y < SCREEN_HEIGHT; y++) {
    for (int x = 0; x < SCREEN_WIDTH; x++) {
      printf("%c ", board[y][x]);
    }
    printf("\n");
  }
}

void move_pacman() {
  switch (direction) {
    case 0:
      pacman_y--;
      break;
    case 1:
      pacman_x++;
      break;
    case 2:
      pacman_y++;
      break;
    case 3:
      pacman_x--;
      break;
  }

  if (board[pacman_y][pacman_x] == '#') {
    direction = 0;
  }
}

void place_food() {
  food_x = rand() % SCREEN_WIDTH;
  food_y = rand() % SCREEN_HEIGHT;
  board[food_y][food_x] = '$';
}

int main() {
  srand(time(NULL));
  for (int i = 0; i < SCREEN_HEIGHT; i++) {
    for (int j = 0; j < SCREEN_WIDTH; j++) {
      board[i][j] = '#';
    }
  }

  board[pacman_y][pacman_x] = 'P';
  place_food();

  while (!board[food_y][food_x] == 'P') {
    move_pacman();
    draw_board();
    sleep(0.05);
  }

  printf("You win!");
  return 0;
}