//GEMINI-pro DATASET v1.0 Category: Table Game ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// 20 columns and 10 rows
#define COLS 20
#define ROWS 10

// These are the indices of the 4 surrounding cells
#define LEFT -1
#define RIGHT 1
#define UP -COLS
#define DOWN COLS

// These are the directions we can move in
#define N 1
#define NE 2
#define E 3
#define SE 4
#define S 5
#define SW 6
#define W 7
#define NW 8

// The table
int table[ROWS][COLS];

// The player's position
int player_x, player_y;

// The exit's position
int exit_x, exit_y;

// The number of moves the player has made
int moves = 0;

// Initialize the table
void init_table() {
  for (int i = 0; i < ROWS; i++) {
    for (int j = 0; j < COLS; j++) {
      if (i == 0 || i == ROWS - 1 || j == 0 || j == COLS - 1) {
        table[i][j] = 1;  // Walls on the borders
      } else {
        table[i][j] = 0;  // Empty cell
      }
    }
  }

  // Place the player in the center
  player_x = ROWS / 2;
  player_y = COLS / 2;

  // Place the exit randomly
  srand(time(NULL));
  exit_x = rand() % (ROWS - 2) + 1;
  exit_y = rand() % (COLS - 2) + 1;
  table[exit_x][exit_y] = 2;  // Mark the exit cell
}

// Draw the table
void draw_table() {
  for (int i = 0; i < ROWS; i++) {
    for (int j = 0; j < COLS; j++) {
      if (table[i][j] == 1) {
        printf("#");  // Wall
      } else if (table[i][j] == 2) {
        printf("E");  // Exit
      } else if (i == player_x && j == player_y) {
        printf("P");  // Player
      } else {
        printf(".");  // Empty cell
      }
    }
    printf("\n");
  }
}

// Check if the player has won
int check_win() {
  return player_x == exit_x && player_y == exit_y;
}

// Move the player in a given direction
void move_player(int direction) {
  int new_x = player_x + N * (direction == N) + NE * (direction == NE) +
               E * (direction == E) + SE * (direction == SE) + S * (direction == S) +
               SW * (direction == SW) + W * (direction == W) + NW * (direction == NW);
  int new_y = player_y + N * (direction == N) + NE * (direction == NE) +
               E * (direction == E) + SE * (direction == SE) + S * (direction == S) +
               SW * (direction == SW) + W * (direction == W) + NW * (direction == NW);

  if (table[new_x][new_y] != 1) {  // If the new cell is not a wall
    player_x = new_x;
    player_y = new_y;
    moves++;
  }
}

// Get the player's input
int get_input() {
  char c = getchar();
  switch (c) {
    case 'w':
      return N;
    case 'e':
      return E;
    case 'd':
      return S;
    case 'x':
      return W;
    case 'z':
      return NW;
    case 'c':
      return NE;
    case 'v':
      return SW;
    case 'b':
      return SE;
    default:
      return 0;
  }
}

// Main game loop
void game_loop() {
  while (!check_win()) {
    draw_table();
    printf("Moves: %d\n", moves);
    int direction = get_input();
    if (direction != 0) {
      move_player(direction);
    }
  }
  draw_table();
  printf("You win!\n");
}

int main() {
  init_table();
  game_loop();
  return 0;
}