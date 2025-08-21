//Gemma-7B DATASET v1.0 Category: Terminal Based Game ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_WIDTH 20
#define MAX_HEIGHT 20

typedef struct Cell {
  int x;
  int y;
  int state;
} Cell;

Cell cells[MAX_WIDTH][MAX_HEIGHT];

void initialize_game() {
  for (int x = 0; x < MAX_WIDTH; x++) {
    for (int y = 0; y < MAX_HEIGHT; y++) {
      cells[x][y].x = x;
      cells[x][y].y = y;
      cells[x][y].state = 0;
    }
  }
}

void draw_board() {
  for (int x = 0; x < MAX_WIDTH; x++) {
    for (int y = 0; y < MAX_HEIGHT; y++) {
      switch (cells[x][y].state) {
        case 0:
          printf(".");
          break;
        case 1:
          printf("X");
          break;
        case 2:
          printf("O");
          break;
      }
    }
    printf("\n");
  }
}

void place_piece(int x, int y, int player) {
  if (cells[x][y].state == 0) {
    cells[x][y].state = player;
  }
}

int check_win(int player) {
  // Check rows
  for (int x = 0; x < MAX_WIDTH; x++) {
    for (int y = 0; y < MAX_HEIGHT; y++) {
      if (cells[x][y].state == player && cells[x][y+1].state == player && cells[x][y+2].state == player) {
        return 1;
      }
    }
  }

  // Check columns
  for (int y = 0; y < MAX_HEIGHT; y++) {
    for (int x = 0; x < MAX_WIDTH; x++) {
      if (cells[x][y].state == player && cells[x+1][y].state == player && cells[x+2][y].state == player) {
        return 1;
      }
    }
  }

  // Check diagonals
  for (int x = 0; x < MAX_WIDTH; x++) {
    for (int y = 0; y < MAX_HEIGHT; y++) {
      if (cells[x][y].state == player && cells[x+1][y-1].state == player && cells[x+2][y+2].state == player) {
        return 1;
      }
    }
  }

  return 0;
}

int main() {
  initialize_game();

  int player = 1;
  int game_over = 0;

  while (!game_over) {
    draw_board();

    int x, y;
    printf("Enter move (x, y): ");
    scanf("%d %d", &x, &y);

    place_piece(x, y, player);

    if (check_win(player) || check_win(player) == 0) {
      game_over = 1;
    }

    player = (player == 1) ? 2 : 1;
  }

  draw_board();

  printf("Game Over!\n");

  return 0;
}