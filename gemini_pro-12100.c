//GEMINI-pro DATASET v1.0 Category: Tic Tac Toe AI ; Style: lively
#include <stdio.h>
#include <stdlib.h>

// Global variables
char board[3][3];
int player_turn; // 1 for player, 2 for AI

// Function to initialize the game board
void init_board() {
  for (int i = 0; i < 3; i++) {
    for (int j = 0; j < 3; j++) {
      board[i][j] = ' ';
    }
  }
}

// Function to print the game board
void print_board() {
  printf("\n");
  for (int i = 0; i < 3; i++) {
    printf("  %c | %c | %c  \n", board[i][0], board[i][1], board[i][2]);
    if (i < 2) {
      printf("----+----+----\n");
    }
  }
  printf("\n");
}

// Function to check if the game is over
int check_winner() {
  // Check rows
  for (int i = 0; i < 3; i++) {
    if (board[i][0] != ' ' && board[i][0] == board[i][1] && board[i][1] == board[i][2]) {
      return board[i][0];
    }
  }

  // Check columns
  for (int j = 0; j < 3; j++) {
    if (board[0][j] != ' ' && board[0][j] == board[1][j] && board[1][j] == board[2][j]) {
      return board[0][j];
    }
  }

  // Check diagonals
  if (board[0][0] != ' ' && board[0][0] == board[1][1] && board[1][1] == board[2][2]) {
    return board[0][0];
  }
  if (board[0][2] != ' ' && board[0][2] == board[1][1] && board[1][1] == board[2][0]) {
    return board[0][2];
  }

  // Check for tie
  int count = 0;
  for (int i = 0; i < 3; i++) {
    for (int j = 0; j < 3; j++) {
      if (board[i][j] != ' ') {
        count++;
      }
    }
  }
  if (count == 9) {
    return 'T';
  }

  return 0;
}

// Function to get the AI's move
int get_ai_move() {
  // Check if the AI can win in one move
  for (int i = 0; i < 3; i++) {
    for (int j = 0; j < 3; j++) {
      if (board[i][j] == ' ') {
        board[i][j] = 'O';
        if (check_winner() == 'O') {
          board[i][j] = ' ';
          return i * 3 + j;
        }
        board[i][j] = ' ';
      }
    }
  }

  // Check if the player can win in one move
  for (int i = 0; i < 3; i++) {
    for (int j = 0; j < 3; j++) {
      if (board[i][j] == ' ') {
        board[i][j] = 'X';
        if (check_winner() == 'X') {
          board[i][j] = ' ';
          return i * 3 + j;
        }
        board[i][j] = ' ';
      }
    }
  }

  // If no win is imminent, play randomly
  while (1) {
    int move = rand() % 9;
    int row = move / 3;
    int col = move % 3;
    if (board[row][col] == ' ') {
      return move;
    }
  }
}

// Function to get the player's move
int get_player_move() {
  int move;
  while (1) {
    printf("Enter your move (1-9): ");
    scanf("%d", &move);
    move--;
    int row = move / 3;
    int col = move % 3;
    if (board[row][col] == ' ') {
      return move;
    } else {
      printf("Invalid move. Try again.\n");
    }
  }
}

// Main game loop
int main() {
  // Initialize the game board
  init_board();

  // Set the player's turn to 1
  player_turn = 1;

  // Game loop
  while (1) {
    // Print the game board
    print_board();

    // Get the player's move
    int move;
    if (player_turn == 1) {
      move = get_player_move();
    } else {
      move = get_ai_move();
    }

    // Update the game board
    int row = move / 3;
    int col = move % 3;
    if (player_turn == 1) {
      board[row][col] = 'X';
    } else {
      board[row][col] = 'O';
    }

    // Check if the game is over
    int winner = check_winner();
    if (winner != 0) {
      print_board();
      if (winner == 'T') {
        printf("Tie game!\n");
      } else {
        printf("%c wins!\n", winner);
      }
      break;
    }

    // Switch player turns
    player_turn = player_turn == 1 ? 2 : 1;
  }

  return 0;
}