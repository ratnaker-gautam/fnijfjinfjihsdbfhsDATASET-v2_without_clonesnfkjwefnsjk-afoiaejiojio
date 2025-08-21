//GEMINI-pro DATASET v1.0 Category: Tic Tac Toe AI ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define BOARD_SIZE 3

// The game board
char board[BOARD_SIZE][BOARD_SIZE];

// The current player
char current_player;

// The winner of the game
char winner;

// Initialize the game board
void init_board() {
  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      board[i][j] = ' ';
    }
  }
}

// Print the game board
void print_board() {
  printf("\n");
  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      printf("%c ", board[i][j]);
    }
    printf("\n");
  }
}

// Check if the game is over
bool is_game_over() {
  // Check for a win
  for (int i = 0; i < BOARD_SIZE; i++) {
    if (board[i][0] == board[i][1] && board[i][1] == board[i][2] && board[i][0] != ' ') {
      winner = board[i][0];
      return true;
    }
    if (board[0][i] == board[1][i] && board[1][i] == board[2][i] && board[0][i] != ' ') {
      winner = board[0][i];
      return true;
    }
  }
  if (board[0][0] == board[1][1] && board[1][1] == board[2][2] && board[0][0] != ' ') {
    winner = board[0][0];
    return true;
  }
  if (board[0][2] == board[1][1] && board[1][1] == board[2][0] && board[0][2] != ' ') {
    winner = board[0][2];
    return true;
  }

  // Check for a tie
  bool tie = true;
  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      if (board[i][j] == ' ') {
        tie = false;
      }
    }
  }
  if (tie) {
    winner = 'T';
    return true;
  }

  // The game is not over
  return false;
}

// Get the player's move
int get_player_move() {
  int move;
  printf("Enter your move (1-9): ");
  scanf("%d", &move);
  return move;
}

// Get the AI's move
int get_ai_move() {
  // The AI will always try to win if possible
  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      if (board[i][j] == ' ') {
        board[i][j] = current_player;
        if (is_game_over()) {
          board[i][j] = ' ';
          return i * 3 + j + 1;
        }
        board[i][j] = ' ';
      }
    }
  }

  // The AI will try to block the player from winning if possible
  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      if (board[i][j] == ' ') {
        board[i][j] = current_player == 'X' ? 'O' : 'X';
        if (is_game_over()) {
          board[i][j] = ' ';
          return i * 3 + j + 1;
        }
        board[i][j] = ' ';
      }
    }
  }

  // The AI will choose a random move
  while (true) {
    int move = rand() % 9 + 1;
    int i = (move - 1) / 3;
    int j = (move - 1) % 3;
    if (board[i][j] == ' ') {
      return move;
    }
  }
}

// Play the game
void play_game() {
  init_board();

  // Set the current player
  current_player = 'X';

  // Play the game until it is over
  while (!is_game_over()) {
    // Get the player's move
    int move = get_player_move();

    // Place the player's move on the board
    int i = (move - 1) / 3;
    int j = (move - 1) % 3;
    board[i][j] = current_player;

    // Check if the player has won
    if (is_game_over()) {
      break;
    }

    // Get the AI's move
    move = get_ai_move();

    // Place the AI's move on the board
    i = (move - 1) / 3;
    j = (move - 1) % 3;
    board[i][j] = current_player == 'X' ? 'O' : 'X';

    // Switch the current player
    current_player = current_player == 'X' ? 'O' : 'X';
  }

  // Print the game board
  print_board();

  // Print the winner
  if (winner == 'X') {
    printf("Player X wins!\n");
  } else if (winner == 'O') {
    printf("AI wins!\n");
  } else {
    printf("Tie!\n");
  }
}

int main() {
  // Seed the random number generator
  srand(time(NULL));

  // Play the game
  play_game();

  return 0;
}