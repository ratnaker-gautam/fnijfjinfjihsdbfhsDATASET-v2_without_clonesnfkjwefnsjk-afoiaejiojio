//GEMINI-pro DATASET v1.0 Category: Pac-Man Game Clone ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>
#include <termios.h>
#include <unistd.h>

#define UP 1
#define DOWN 2
#define LEFT 3
#define RIGHT 4

int ROWS = 25;
int COLS = 50;

char grid[25][50];
int pac_row;
int pac_col;
int points;

void init_grid() {
  for (int i = 0; i < ROWS; i++) {
    for (int j = 0; j < COLS; j++) {
      grid[i][j] = ' ';
    }
  }
}

void print_grid() {
  system("clear");
  for (int i = 0; i < ROWS; i++) {
    for (int j = 0; j < COLS; j++) {
      printf("%c", grid[i][j]);
    }
    printf("\n");
  }
}

void place_pac_man() {
  pac_row = ROWS / 2;
  pac_col = COLS / 2;
  grid[pac_row][pac_col] = 'P';
}

void place_dots() {
  for (int i = 0; i < ROWS; i++) {
    for (int j = 0; j < COLS; j++) {
      if (grid[i][j] == ' ') {
        if (rand() % 10 == 0) {
          grid[i][j] = '.';
        }
      }
    }
  }
}

void move_pac_man(int direction) {
  switch (direction) {
    case UP:
      if (pac_row > 0) {
        grid[pac_row][pac_col] = ' ';
        pac_row--;
        grid[pac_row][pac_col] = 'P';
      }
      break;
    case DOWN:
      if (pac_row < ROWS - 1) {
        grid[pac_row][pac_col] = ' ';
        pac_row++;
        grid[pac_row][pac_col] = 'P';
      }
      break;
    case LEFT:
      if (pac_col > 0) {
        grid[pac_row][pac_col] = ' ';
        pac_col--;
        grid[pac_row][pac_col] = 'P';
      }
      break;
    case RIGHT:
      if (pac_col < COLS - 1) {
        grid[pac_row][pac_col] = ' ';
        pac_col++;
        grid[pac_row][pac_col] = 'P';
      }
      break;
  }
}

bool read_input() {
  struct termios oldt, newt;
  tcgetattr(STDIN_FILENO, &oldt);
  newt = oldt;
  newt.c_lflag &= ~(ICANON | ECHO);
  tcsetattr(STDIN_FILENO, TCSANOW, &newt);

  int c = getchar();

  tcsetattr(STDIN_FILENO, TCSANOW, &oldt);

  switch (c) {
    case 'w':
    case 'W':
      move_pac_man(UP);
      break;
    case 'a':
    case 'A':
      move_pac_man(LEFT);
      break;
    case 's':
    case 'S':
      move_pac_man(DOWN);
      break;
    case 'd':
    case 'D':
      move_pac_man(RIGHT);
      break;
    case 'q':
    case 'Q':
      return false;
  }

  return true;
}

void game_loop() {
  while (true) {
    if (!read_input()) {
      break;
    }

    print_grid();

    if (grid[pac_row][pac_col] == '.') {
      points++;
      grid[pac_row][pac_col] = ' ';
    }
  }
}

int main() {
  srand(time(NULL));

  init_grid();
  place_pac_man();
  place_dots();
  print_grid();

  game_loop();

  printf("Game over! You scored %d points.\n", points);

  return 0;
}