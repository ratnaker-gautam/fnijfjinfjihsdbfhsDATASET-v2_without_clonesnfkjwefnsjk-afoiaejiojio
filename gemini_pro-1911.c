//GEMINI-pro DATASET v1.0 Category: Table Game ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define TABLE_SIZE 10

// Table game board
int table[TABLE_SIZE][TABLE_SIZE];

// Player positions
int player1_x, player1_y;
int player2_x, player2_y;

// Game state
int game_state; // 0 - ongoing, 1 - player 1 wins, 2 - player 2 wins

// Initialize the game
void init_game() {
  // Set the table to all zeros
  for (int i = 0; i < TABLE_SIZE; i++) {
    for (int j = 0; j < TABLE_SIZE; j++) {
      table[i][j] = 0;
    }
  }

  // Place the players in their starting positions
  player1_x = 0;
  player1_y = 0;
  player2_x = TABLE_SIZE - 1;
  player2_y = TABLE_SIZE - 1;

  // Set the game state to ongoing
  game_state = 0;
}

// Draw the game board
void draw_board() {
  // Clear the screen
  system("clear");

  // Print the table
  for (int i = 0; i < TABLE_SIZE; i++) {
    for (int j = 0; j < TABLE_SIZE; j++) {
      if (table[i][j] == 0) {
        printf(" ");
      } else if (table[i][j] == 1) {
        printf("X");
      } else if (table[i][j] == 2) {
        printf("O");
      }
    }
    printf("\n");
  }

  // Print the player positions
  printf("Player 1: (%d, %d)\n", player1_x, player1_y);
  printf("Player 2: (%d, %d)\n", player2_x, player2_y);
}

// Get player input
void get_player_input(int player) {
  char input;

  // Get the player's input
  printf("Player %d, enter your move (w, a, s, d): ", player);
  scanf(" %c", &input);

  // Move the player based on the input
  switch (input) {
    case 'w':
      if (player == 1) {
        player1_y--;
      } else {
        player2_y--;
      }
      break;
    case 'a':
      if (player == 1) {
        player1_x--;
      } else {
        player2_x--;
      }
      break;
    case 's':
      if (player == 1) {
        player1_y++;
      } else {
        player2_y++;
      }
      break;
    case 'd':
      if (player == 1) {
        player1_x++;
      } else {
        player2_x++;
      }
      break;
  }
}

// Check for a winner
int check_for_winner() {
  // Check if either player has reached the other side of the table
  if (player1_x == TABLE_SIZE - 1 && player1_y == TABLE_SIZE - 1) {
    return 1;
  } else if (player2_x == 0 && player2_y == 0) {
    return 2;
  }

  // Check if either player has been blocked by the other player
  if (table[player1_x][player1_y] == 2 || table[player2_x][player2_y] == 1) {
    return 3;
  }

  // Otherwise, the game is still ongoing
  return 0;
}

// Main game loop
int main() {
  // Initialize the game
  init_game();

  // Draw the game board
  draw_board();

  // Main game loop
  while (game_state == 0) {
    // Get player 1's input
    get_player_input(1);

    // Draw the game board
    draw_board();

    // Check for a winner
    int winner = check_for_winner();
    if (winner != 0) {
      game_state = winner;
      break;
    }

    // Get player 2's input
    get_player_input(2);

    // Draw the game board
    draw_board();

    // Check for a winner
    winner = check_for_winner();
    if (winner != 0) {
      game_state = winner;
      break;
    }
  }

  // Print the game over message
  if (game_state == 1) {
    printf("Player 1 wins!\n");
  } else if (game_state == 2) {
    printf("Player 2 wins!\n");
  } else if (game_state == 3) {
    printf("Tie!\n");
  }

  return 0;
}