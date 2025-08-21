//GEMINI-pro DATASET v1.0 Category: Table Game ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#define ROWS 8
#define COLS 10

char table[ROWS][COLS];
int player_x, player_y;

void init_table() {
  for (int i = 0; i < ROWS; i++) {
    for (int j = 0; j < COLS; j++) {
      table[i][j] = '.';
    }
  }
}

void print_table() {
  for (int i = 0; i < ROWS; i++) {
    for (int j = 0; j < COLS; j++) {
      printf("%c", table[i][j]);
    }
    printf("\n");
  }
}

int main() {
  srand(time(0));
  init_table();

  // Place the player at a random position.
  player_x = rand() % COLS;
  player_y = rand() % ROWS;
  table[player_y][player_x] = 'P';

  while (1) {
    // Get the player's input.
    char input = getchar();

    // Move the player based on the input.
    switch (input) {
      case 'w':
        if (player_y > 0) {
          table[player_y][player_x] = '.';
          player_y--;
          table[player_y][player_x] = 'P';
        }
        break;
      case 's':
        if (player_y < ROWS - 1) {
          table[player_y][player_x] = '.';
          player_y++;
          table[player_y][player_x] = 'P';
        }
        break;
      case 'a':
        if (player_x > 0) {
          table[player_y][player_x] = '.';
          player_x--;
          table[player_y][player_x] = 'P';
        }
        break;
      case 'd':
        if (player_x < COLS - 1) {
          table[player_y][player_x] = '.';
          player_x++;
          table[player_y][player_x] = 'P';
        }
        break;
    }

    // Print the updated table.
    system("clear");
    print_table();
  }

  return 0;
}