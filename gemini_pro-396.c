//GEMINI-pro DATASET v1.0 Category: Terminal Based Game ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Define the game board
#define BOARD_SIZE 10
char board[BOARD_SIZE][BOARD_SIZE];

// Define the player's position
int player_x, player_y;

// Define the goal position
int goal_x, goal_y;

// Function to initialize the game board
void init_board() {
  // Fill the board with spaces
  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      board[i][j] = ' ';
    }
  }

  // Place the player in the starting position
  player_x = 0;
  player_y = 0;

  // Place the goal in a random position
  srand(time(NULL));
  goal_x = rand() % BOARD_SIZE;
  goal_y = rand() % BOARD_SIZE;

  // Place obstacles on the board
  for (int i = 0; i < 10; i++) {
    int x = rand() % BOARD_SIZE;
    int y = rand() % BOARD_SIZE;
    if (board[x][y] == ' ') {
      board[x][y] = '#';
    }
  }
}

// Function to print the game board
void print_board() {
  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      printf("%c", board[i][j]);
    }
    printf("\n");
  }
}

// Function to move the player
void move_player(char direction) {
  switch (direction) {
    case 'w':
      if (player_y > 0 && board[player_y - 1][player_x] != '#') {
        player_y--;
      }
      break;
    case 'a':
      if (player_x > 0 && board[player_y][player_x - 1] != '#') {
        player_x--;
      }
      break;
    case 's':
      if (player_y < BOARD_SIZE - 1 && board[player_y + 1][player_x] != '#') {
        player_y++;
      }
      break;
    case 'd':
      if (player_x < BOARD_SIZE - 1 && board[player_y][player_x + 1] != '#') {
        player_x++;
      }
      break;
  }
}

// Function to check if the player has reached the goal
int check_goal() {
  return player_x == goal_x && player_y == goal_y;
}

// Main game loop
int main() {
  // Initialize the game board
  init_board();

  // Print the game board
  print_board();

  // Get the player's input
  char input;
  while ((input = getchar()) != 'q') {
    // Move the player
    move_player(input);

    // Print the game board
    print_board();

    // Check if the player has reached the goal
    if (check_goal()) {
      printf("You win!\n");
      break;
    }
  }

  return 0;
}