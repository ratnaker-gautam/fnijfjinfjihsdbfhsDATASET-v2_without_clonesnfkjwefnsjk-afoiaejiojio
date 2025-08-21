//GEMINI-pro DATASET v1.0 Category: Tic Tac Toe AI ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the board size
#define BOARD_SIZE 3

// Define the player symbols
#define PLAYER_X 'X'
#define PLAYER_O 'O'
#define EMPTY ' '

// Define the game states
#define GAME_IN_PROGRESS 0
#define PLAYER_X_WON 1
#define PLAYER_O_WON 2
#define TIE 3

// Define the AI difficulty levels
#define AI_EASY 0
#define AI_MEDIUM 1
#define AI_HARD 2

// Create a struct to represent the game board
typedef struct {
  char board[BOARD_SIZE][BOARD_SIZE];
  int player_turn;  
  int state;       
  int ai_difficulty; 
} game_board;

// Create a function to initialize the game board
void init_board(game_board *board) {
  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      board->board[i][j] = EMPTY;
    }
  }
  board->player_turn = 1;
  board->state = GAME_IN_PROGRESS;
}

// Create a function to print the game board
void print_board(game_board *board) {
  printf("\n");
  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      printf("%c ", board->board[i][j]);
    }
    printf("\n");
  }
  printf("\n");
}

// Create a function to check if a player has won
int check_win(game_board *board) {
  // Check rows
  for (int i = 0; i < BOARD_SIZE; i++) {
    if (board->board[i][0] != EMPTY &&
        board->board[i][0] == board->board[i][1] &&
        board->board[i][1] == board->board[i][2]) {
      return board->board[i][0] == PLAYER_X ? PLAYER_X_WON : PLAYER_O_WON;
    }
  }

  // Check columns
  for (int i = 0; i < BOARD_SIZE; i++) {
    if (board->board[0][i] != EMPTY &&
        board->board[0][i] == board->board[1][i] &&
        board->board[1][i] == board->board[2][i]) {
      return board->board[0][i] == PLAYER_X ? PLAYER_X_WON : PLAYER_O_WON;
    }
  }

  // Check diagonals
  if (board->board[0][0] != EMPTY &&
      board->board[0][0] == board->board[1][1] &&
      board->board[1][1] == board->board[2][2]) {
    return board->board[0][0] == PLAYER_X ? PLAYER_X_WON : PLAYER_O_WON;
  }

  if (board->board[0][2] != EMPTY &&
      board->board[0][2] == board->board[1][1] &&
      board->board[1][1] == board->board[2][0]) {
    return board->board[0][2] == PLAYER_X ? PLAYER_X_WON : PLAYER_O_WON;
  }

  // Check if the board is full
  int full = 1;
  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      if (board->board[i][j] == EMPTY) {
        full = 0;
        break;
      }
    }
  }

  return full ? TIE : GAME_IN_PROGRESS;
}

// Create a function to get the AI move
int get_ai_move(game_board *board) {
  int move = -1;

  // Check if the AI can win in one move
  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      if (board->board[i][j] == EMPTY) {
        board->board[i][j] = board->player_turn == 1 ? PLAYER_O : PLAYER_X;
        if (check_win(board) == (board->player_turn == 1 ? PLAYER_O_WON : PLAYER_X_WON)) {
          move = i * BOARD_SIZE + j;
          board->board[i][j] = EMPTY;
          break;
        }
        board->board[i][j] = EMPTY;
      }
    }
  }

  // Check if the player can win in one move
  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      if (board->board[i][j] == EMPTY) {
        board->board[i][j] = board->player_turn == 1 ? PLAYER_X : PLAYER_O;
        if (check_win(board) == (board->player_turn == 1 ? PLAYER_X_WON : PLAYER_O_WON)) {
          move = i * BOARD_SIZE + j;
          board->board[i][j] = EMPTY;
          break;
        }
        board->board[i][j] = EMPTY;
      }
    }
  }

  // If the AI can't win or block the player, make a random move
  if (move == -1) {
    while (move == -1) {
      int i = rand() % BOARD_SIZE;
      int j = rand() % BOARD_SIZE;
      if (board->board[i][j] == EMPTY) {
        move = i * BOARD_SIZE + j;
      }
    }
  }

  return move;
}

// Create a function to play the game
void play_game(game_board *board) {
  int move;

  while (board->state == GAME_IN_PROGRESS) {
    // Get the player move
    if (board->player_turn == 1) {
      printf("Enter your move (row, column): ");
      scanf("%d %d", &move, &move);
      move--;
    } else {
      // Get the AI move
      move = get_ai_move(board);
    }

    // Check if the move is valid
    if (move < 0 || move >= BOARD_SIZE * BOARD_SIZE || board->board[move / BOARD_SIZE][move % BOARD_SIZE] != EMPTY) {
      printf("Invalid move. Try again.\n");
      continue;
    }

    // Make the move
    board->board[move / BOARD_SIZE][move % BOARD_SIZE] = board->player_turn == 1 ? PLAYER_X : PLAYER_O;

    // Check if the game is over
    board->state = check_win(board);

    // Print the game board
    print_board(board);

    // Switch the player turn
    board->player_turn = board->player_turn == 1 ? 2 : 1;
  }

  // Print the game result
  switch (board->state) {
    case PLAYER_X_WON:
      printf("Player X wins!\n");
      break;
    case PLAYER_O_WON:
      printf("Player O wins!\n");
      break;
    case TIE:
      printf("Tie!\n");
      break;
  }
}

// Main function
int main() {
  // Initialize the game board
  game_board board;
  init_board(&board);

  // Set the AI difficulty
  board.ai_difficulty = AI_EASY;

  // Play the game
  play_game(&board);

  return 0;
}