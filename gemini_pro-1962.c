//GEMINI-pro DATASET v1.0 Category: Tic Tac Toe AI ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BOARD_SIZE 3
#define PLAYER_1 'X'
#define PLAYER_2 'O'
#define EMPTY ' '

// Function to print the board
void print_board(char board[BOARD_SIZE][BOARD_SIZE]) {
  printf("\n");
  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      printf("%c ", board[i][j]);
    }
    printf("\n");
  }
  printf("\n");
}

// Function to check if the board is full
int is_board_full(char board[BOARD_SIZE][BOARD_SIZE]) {
  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      if (board[i][j] == EMPTY) {
        return 0;
      }
    }
  }
  return 1;
}

// Function to check if the player has won
int has_player_won(char board[BOARD_SIZE][BOARD_SIZE], char player) {
  // Check rows
  for (int i = 0; i < BOARD_SIZE; i++) {
    if (board[i][0] == player && board[i][1] == player && board[i][2] == player) {
      return 1;
    }
  }

  // Check columns
  for (int j = 0; j < BOARD_SIZE; j++) {
    if (board[0][j] == player && board[1][j] == player && board[2][j] == player) {
      return 1;
    }
  }

  // Check diagonals
  if (board[0][0] == player && board[1][1] == player && board[2][2] == player) {
    return 1;
  }
  if (board[0][2] == player && board[1][1] == player && board[2][0] == player) {
    return 1;
  }

  return 0;
}

// Function to get the best move for the AI
int get_best_move(char board[BOARD_SIZE][BOARD_SIZE], char player) {
  // Create a list of all possible moves
  int possible_moves[BOARD_SIZE * BOARD_SIZE];
  int num_possible_moves = 0;
  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      if (board[i][j] == EMPTY) {
        possible_moves[num_possible_moves] = i * BOARD_SIZE + j;
        num_possible_moves++;
      }
    }
  }

  // Shuffle the list of possible moves
  srand(time(NULL));
  for (int i = 0; i < num_possible_moves; i++) {
    int j = rand() % num_possible_moves;
    int temp = possible_moves[i];
    possible_moves[i] = possible_moves[j];
    possible_moves[j] = temp;
  }

  // Try each possible move and see if it results in a win for the AI
  for (int i = 0; i < num_possible_moves; i++) {
    int move = possible_moves[i];
    int row = move / BOARD_SIZE;
    int col = move % BOARD_SIZE;
    board[row][col] = player;
    if (has_player_won(board, player)) {
      return move;
    }
    board[row][col] = EMPTY;
  }

  // If no move results in a win for the AI, return a random move
  return possible_moves[rand() % num_possible_moves];
}

// Function to play the game
void play_game() {
  // Create the game board
  char board[BOARD_SIZE][BOARD_SIZE];
  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      board[i][j] = EMPTY;
    }
  }

  // Get the first move from the player
  int move;
  printf("Enter your move (row, column): ");
  scanf("%d %d", &move, &move);

  // Convert the move to a 1D array index
  move = move * BOARD_SIZE + move;

  // Place the player's move on the board
  board[move / BOARD_SIZE][move % BOARD_SIZE] = PLAYER_1;

  // Print the board
  print_board(board);

  // Continue playing the game until someone wins or the board is full
  while (!is_board_full(board) && !has_player_won(board, PLAYER_1) && !has_player_won(board, PLAYER_2)) {
    // Get the AI's move
    move = get_best_move(board, PLAYER_2);

    // Place the AI's move on the board
    board[move / BOARD_SIZE][move % BOARD_SIZE] = PLAYER_2;

    // Print the board
    print_board(board);

    // Get the player's move
    printf("Enter your move (row, column): ");
    scanf("%d %d", &move, &move);

    // Convert the move to a 1D array index
    move = move * BOARD_SIZE + move;

    // Place the player's move on the board
    board[move / BOARD_SIZE][move % BOARD_SIZE] = PLAYER_1;

    // Print the board
    print_board(board);
  }

  // Check if the player has won
  if (has_player_won(board, PLAYER_1)) {
    printf("You win!\n");
  } else if (has_player_won(board, PLAYER_2)) {
    printf("The AI wins!\n");
  } else {
    printf("Tie!\n");
  }
}

// Main function
int main() {
  // Play the game
  play_game();

  return 0;
}