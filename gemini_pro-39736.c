//GEMINI-pro DATASET v1.0 Category: Table Game ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define TABLE_SIZE 10

// Define the table
int table[TABLE_SIZE][TABLE_SIZE];

// Define the player positions
int player1_x = 0;
int player1_y = 0;
int player2_x = TABLE_SIZE - 1;
int player2_y = TABLE_SIZE - 1;

// Define the goal positions
int goal1_x = TABLE_SIZE - 1;
int goal1_y = 0;
int goal2_x = 0;
int goal2_y = TABLE_SIZE - 1;

// Define the movement directions
int dx[] = {0, 1, 0, -1};
int dy[] = {1, 0, -1, 0};

// Initialize the table
void init_table() {
  for (int i = 0; i < TABLE_SIZE; i++) {
    for (int j = 0; j < TABLE_SIZE; j++) {
      table[i][j] = 0;
    }
  }

  // Set the player positions
  table[player1_x][player1_y] = 1;
  table[player2_x][player2_y] = 2;

  // Set the goal positions
  table[goal1_x][goal1_y] = 3;
  table[goal2_x][goal2_y] = 4;
}

// Print the table
void print_table() {
  for (int i = 0; i < TABLE_SIZE; i++) {
    for (int j = 0; j < TABLE_SIZE; j++) {
      printf("%d ", table[i][j]);
    }
    printf("\n");
  }
}

// Check if a player has reached the goal
int check_win(int player_x, int player_y, int goal_x, int goal_y) {
  if (player_x == goal_x && player_y == goal_y) {
    return 1;
  }
  return 0;
}

// Get a valid move for a player
int get_valid_move(int player_x, int player_y) {
  int move;
  do {
    printf("Enter a move (0: up, 1: right, 2: down, 3: left): ");
    scanf("%d", &move);
  } while (move < 0 || move > 3 || table[player_x + dx[move]][player_y + dy[move]] != 0);
  return move;
}

// Main game loop
void game_loop() {
  int player_turn = 1;

  while (1) {
    // Print the table
    print_table();

    // Get the current player's position
    int player_x = (player_turn == 1) ? player1_x : player2_x;
    int player_y = (player_turn == 1) ? player1_y : player2_y;

    // Check if the player has reached the goal
    int win = check_win(player_x, player_y, (player_turn == 1) ? goal1_x : goal2_x, (player_turn == 1) ? goal1_y : goal2_y);
    if (win) {
      printf("Player %d wins!\n", player_turn);
      break;
    }

    // Get a valid move for the player
    int move = get_valid_move(player_x, player_y);

    // Update the player's position
    player_x += dx[move];
    player_y += dy[move];

    // Update the table
    table[player_x][player_y] = (player_turn == 1) ? 1 : 2;
    table[player_turn == 1 ? player1_x : player2_x][player_turn == 1 ? player1_y : player2_y] = 0;

    // Switch players
    player_turn = (player_turn == 1) ? 2 : 1;
  }
}

// Main function
int main() {
  // Initialize the random number generator
  srand(time(NULL));

  // Initialize the table
  init_table();

  // Start the game loop
  game_loop();

  return 0;
}