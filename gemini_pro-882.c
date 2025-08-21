//GEMINI-pro DATASET v1.0 Category: Tic Tac Toe AI ; Style: recursive
#include <stdio.h>
#include <stdlib.h>

#define SIZE 3
#define EMPTY 0
#define HUMAN 1
#define AI 2

// Function to check if a player has won
int check_win(int board[][SIZE]) {
  // Check rows
  for (int i = 0; i < SIZE; i++) {
    if (board[i][0] != EMPTY && board[i][0] == board[i][1] && board[i][1] == board[i][2]) {
      return board[i][0];
    }
  }

  // Check columns
  for (int j = 0; j < SIZE; j++) {
    if (board[0][j] != EMPTY && board[0][j] == board[1][j] && board[1][j] == board[2][j]) {
      return board[0][j];
    }
  }

  // Check diagonals
  if (board[0][0] != EMPTY && board[0][0] == board[1][1] && board[1][1] == board[2][2]) {
    return board[0][0];
  }
  if (board[2][0] != EMPTY && board[2][0] == board[1][1] && board[1][1] == board[0][2]) {
    return board[2][0];
  }

  // No winner yet
  return EMPTY;
}

// Function to print the board
void print_board(int board[][SIZE]) {
  for (int i = 0; i < SIZE; i++) {
    for (int j = 0; j < SIZE; j++) {
      switch (board[i][j]) {
        case EMPTY:
          printf(" ");
          break;
        case HUMAN:
          printf("X");
          break;
        case AI:
          printf("O");
          break;
      }
      if (j < SIZE - 1) {
        printf("|");
      }
    }
    if (i < SIZE - 1) {
      printf("\n---+---+---\n");
    }
  }
  printf("\n");
}

// Function to get the next move of the human player
int get_human_move(int board[][SIZE]) {
  int move;

  while (1) {
    printf("Enter your move (1-9): ");
    scanf("%d", &move);

    // Check if the move is valid
    if (move < 1 || move > 9) {
      printf("Invalid move. Please try again.\n");
      continue;
    }

    move--; // Convert to 0-based index

    int row = move / SIZE;
    int col = move % SIZE;

    if (board[row][col] != EMPTY) {
      printf("That square is already occupied. Please try again.\n");
      continue;
    }

    break;
  }

  return move;
}

// Function to get the next move of the AI player
int get_ai_move(int board[][SIZE]) {
  // Check if the AI can win in the next move
  for (int i = 0; i < SIZE; i++) {
    for (int j = 0; j < SIZE; j++) {
      if (board[i][j] == EMPTY) {
        board[i][j] = AI;
        if (check_win(board) == AI) {
          board[i][j] = EMPTY;
          return i * SIZE + j;
        }
        board[i][j] = EMPTY;
      }
    }
  }

  // Check if the human player can win in the next move
  for (int i = 0; i < SIZE; i++) {
    for (int j = 0; j < SIZE; j++) {
      if (board[i][j] == EMPTY) {
        board[i][j] = HUMAN;
        if (check_win(board) == HUMAN) {
          board[i][j] = EMPTY;
          return i * SIZE + j;
        }
        board[i][j] = EMPTY;
      }
    }
  }

  // Otherwise, make a random move
  while (1) {
    int move = rand() % 9;

    int row = move / SIZE;
    int col = move % SIZE;

    if (board[row][col] == EMPTY) {
      return move;
    }
  }
}

// Function to play a game of Tic-Tac-Toe
void play_game() {
  // Initialize the game board
  int board[SIZE][SIZE] = {
    {EMPTY, EMPTY, EMPTY},
    {EMPTY, EMPTY, EMPTY},
    {EMPTY, EMPTY, EMPTY},
  };

  // Print the game board
  print_board(board);

  // Get the first move of the human player
  int move = get_human_move(board);

  // Update the game board
  board[move / SIZE][move % SIZE] = HUMAN;

  // Check if the human player has won
  int winner = check_win(board);
  if (winner == HUMAN) {
    printf("Human wins!\n");
    return;
  }

  // Get the next move of the AI player
  move = get_ai_move(board);

  // Update the game board
  board[move / SIZE][move % SIZE] = AI;

  // Print the game board
  print_board(board);

  // Check if the AI player has won
  winner = check_win(board);
  if (winner == AI) {
    printf("AI wins!\n");
    return;
  }

  // Check if the game is a draw
  if (check_win(board) == EMPTY) {
    printf("Draw!\n");
    return;
  }

  // Continue playing the game
  play_game();
}

int main() {
  // Seed the random number generator
  srand(time(NULL));

  // Play a game of Tic-Tac-Toe
  play_game();

  return 0;
}