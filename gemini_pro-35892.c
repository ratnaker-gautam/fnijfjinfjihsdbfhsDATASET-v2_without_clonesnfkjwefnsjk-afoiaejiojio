//GEMINI-pro DATASET v1.0 Category: Pac-Man Game Clone ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>

#define WIDTH 28
#define HEIGHT 36
#define PACMAN 'O'
#define WALL '#'
#define FOOD '.'
#define GHOST 'G'

char board[HEIGHT][WIDTH];
int pacman_x, pacman_y;
int ghosts[4][2];
int score;

void init_board() {
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      if (i == 0 || i == HEIGHT - 1 || j == 0 || j == WIDTH - 1) {
        board[i][j] = WALL;
      } else {
        board[i][j] = FOOD;
      }
    }
  }
  board[14][14] = PACMAN;
  pacman_x = 14;
  pacman_y = 14;
  for (int i = 0; i < 4; i++) {
    ghosts[i][0] = rand() % (WIDTH - 2) + 1;
    ghosts[i][1] = rand() % (HEIGHT - 2) + 1;
  }
  score = 0;
}

void draw_board() {
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      printf("%c", board[i][j]);
    }
    printf("\n");
  }
}

void move_pacman(int dx, int dy) {
  if (board[pacman_x + dx][pacman_y + dy] != WALL) {
    board[pacman_x][pacman_y] = FOOD;
    pacman_x += dx;
    pacman_y += dy;
    board[pacman_x][pacman_y] = PACMAN;
  }
}

void move_ghosts() {
  for (int i = 0; i < 4; i++) {
    int dx = rand() % 3 - 1;
    int dy = rand() % 3 - 1;
    if (board[ghosts[i][0] + dx][ghosts[i][1] + dy] != WALL) {
      board[ghosts[i][0]][ghosts[i][1]] = FOOD;
      ghosts[i][0] += dx;
      ghosts[i][1] += dy;
      board[ghosts[i][0]][ghosts[i][1]] = GHOST;
    }
  }
}

int check_collisions() {
  for (int i = 0; i < 4; i++) {
    if (pacman_x == ghosts[i][0] && pacman_y == ghosts[i][1]) {
      return 1;
    }
  }
  return 0;
}

int main() {
  init_board();
  while (!check_collisions()) {
    draw_board();
    char input;
    scanf(" %c", &input);
    switch (input) {
      case 'w':
        move_pacman(-1, 0);
        break;
      case 's':
        move_pacman(1, 0);
        break;
      case 'a':
        move_pacman(0, -1);
        break;
      case 'd':
        move_pacman(0, 1);
        break;
    }
    move_ghosts();
  }
  printf("Game over! You scored %d points.\n", score);
  return 0;
}