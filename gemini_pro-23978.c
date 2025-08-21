//GEMINI-pro DATASET v1.0 Category: Terminal Based Game ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Game Constants
#define BOARD_SIZE 10
#define MAX_PLAYERS 4
#define MAX_TURNS 100
#define MIN_TURNS_TO_WIN 5

// Game Variables
int board[BOARD_SIZE][BOARD_SIZE];
int player_turns[MAX_PLAYERS];
int current_player;
int turns_played;
int game_over;

// Function Declarations
void init_game();
void print_board();
int get_player_input();
void make_move(int player, int row, int col);
int check_win(int player);
void declare_winner(int player);

int main() {
  // Initialize the game
  init_game();

  // Game loop
  while (!game_over) {
    // Print the board
    print_board();

    // Get player input
    int row, col;
    int player = get_player_input();
    printf("\nPlayer %d's turn:\n", player + 1);
    printf("Enter row: ");
    scanf("%d", &row);
    printf("Enter column: ");
    scanf("%d", &col);

    // Make the move
    make_move(player, row, col);

    // Check if the player has won
    if (check_win(player)) {
      declare_winner(player);
      game_over = 1;
    } else {
      // Increment the number of turns played
      turns_played++;
    }

    // Check if the maximum number of turns has been reached
    if (turns_played >= MAX_TURNS) {
      printf("\nGame over! No winner.\n");
      game_over = 1;
    }
  }

  return 0;
}

void init_game() {
  // Clear the board
  memset(board, 0, sizeof(board));

  // Initialize the player turns
  for (int i = 0; i < MAX_PLAYERS; i++) {
    player_turns[i] = 0;
  }

  // Set the current player to 0
  current_player = 0;

  // Set the number of turns played to 0
  turns_played = 0;

  // Set the game over flag to false
  game_over = 0;
}

void print_board() {
  printf("\n");
  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      if (board[i][j] == 0) {
        printf("  ");
      } else {
        printf("%d ", board[i][j]);
      }
    }
    printf("\n");
  }
}

int get_player_input() {
  // Get the player input
  int player;
  printf("Enter player number (1-%d): ", MAX_PLAYERS);
  scanf("%d", &player);
  player--;  // Adjust player number to 0-based index

  // Validate the player input
  if (player < 0 || player >= MAX_PLAYERS || player_turns[player] >= MIN_TURNS_TO_WIN) {
    printf("Invalid player input. Please enter a valid player number.\n");
    return -1;
  }

  return player;
}

void make_move(int player, int row, int col) {
  // Validate the move
  if (row < 0 || row >= BOARD_SIZE || col < 0 || col >= BOARD_SIZE || board[row][col] != 0) {
    printf("Invalid move. Please enter a valid row and column.\n");
    return;
  }

  // Make the move
  board[row][col] = player + 1;

  // Increment the number of turns played by the player
  player_turns[player]++;
}

int check_win(int player) {
  // Check horizontal wins
  for (int i = 0; i < BOARD_SIZE; i++) {
    int count = 0;
    for (int j = 0; j < BOARD_SIZE; j++) {
      if (board[i][j] == player + 1) {
        count++;
      }
    }
    if (count >= MIN_TURNS_TO_WIN) {
      return 1;
    }
  }

  // Check vertical wins
  for (int j = 0; j < BOARD_SIZE; j++) {
    int count = 0;
    for (int i = 0; i < BOARD_SIZE; i++) {
      if (board[i][j] == player + 1) {
        count++;
      }
    }
    if (count >= MIN_TURNS_TO_WIN) {
      return 1;
    }
  }

  // Check diagonal wins
  int count1 = 0;
  for (int i = 0; i < BOARD_SIZE; i++) {
    if (board[i][i] == player + 1) {
      count1++;
    }
  }
  if (count1 >= MIN_TURNS_TO_WIN) {
    return 1;
  }

  int count2 = 0;
  for (int i = 0; i < BOARD_SIZE; i++) {
    if (board[i][BOARD_SIZE - 1 - i] == player + 1) {
      count2++;
    }
  }
  if (count2 >= MIN_TURNS_TO_WIN) {
    return 1;
  }

  // No win yet
  return 0;
}

void declare_winner(int player) {
  printf("\nPlayer %d wins!\n", player + 1);
}