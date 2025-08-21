//GEMINI-pro DATASET v1.0 Category: Space Invaders Game Clone ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <termios.h>
#include <unistd.h>

#define WIDTH  80
#define HEIGHT 24
#define SHIP_X 40
#define SHIP_Y 22

char board[HEIGHT][WIDTH];
int ship_x = SHIP_X;
int ship_y = SHIP_Y;
int score = 0;

void init_board() {
  int i, j;
  for (i = 0; i < HEIGHT; i++) {
    for (j = 0; j < WIDTH; j++) {
      board[i][j] = ' ';
    }
  }
}

void draw_board() {
  int i, j;
  for (i = 0; i < HEIGHT; i++) {
    for (j = 0; j < WIDTH; j++) {
      printf("%c", board[i][j]);
    }
    printf("\n");
  }
}

void move_ship(int dx) {
  if (ship_x + dx >= 0 && ship_x + dx < WIDTH) {
    ship_x += dx;
  }
}

void fire_bullet() {
  int i;
  for (i = ship_y - 1; i >= 0; i--) {
    if (board[i][ship_x] == ' ') {
      board[i][ship_x] = '|';
      break;
    }
  }
}

void move_bullets() {
  int i, j;
  for (i = 0; i < HEIGHT; i++) {
    for (j = 0; j < WIDTH; j++) {
      if (board[i][j] == '|') {
        if (i == 0) {
          board[i][j] = ' ';
        } else {
          board[i][j] = ' ';
          board[i - 1][j] = '|';
        }
      }
    }
  }
}

void check_collisions() {
  int i, j;
  for (i = 0; i < HEIGHT; i++) {
    for (j = 0; j < WIDTH; j++) {
      if (board[i][j] == '|' && board[i][j + 1] == 'X') {
        board[i][j] = ' ';
        board[i][j + 1] = ' ';
        score++;
      }
    }
  }
}

int main() {
  int c;
  struct termios oldt, newt;

  tcgetattr(STDIN_FILENO, &oldt);
  newt = oldt;
  newt.c_lflag &= ~(ICANON | ECHO);
  tcsetattr(STDIN_FILENO, TCSANOW, &newt);

  init_board();
  draw_board();

  while (1) {
    c = getchar();

    switch (c) {
      case 'a':
        move_ship(-1);
        break;
      case 'd':
        move_ship(1);
        break;
      case ' ':
        fire_bullet();
        break;
      case 'q':
        tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
        return 0;
    }

    move_bullets();
    check_collisions();
    draw_board();

    printf("Score: %d\n", score);
  }

  tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
  return 0;
}