//GEMINI-pro DATASET v1.0 Category: Tic Tac Toe AI ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BOARD_SIZE 3
#define EMPTY_CELL 0
#define PLAYER_X 1
#define PLAYER_O 2

char board[BOARD_SIZE][BOARD_SIZE];
int current_player;

void initialize_board() {
  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      board[i][j] = EMPTY_CELL;
    }
  }
}

void print_board() {
  printf("  1 2 3\n");
  for (int i = 0; i < BOARD_SIZE; i++) {
    printf("%d ", i + 1);
    for (int j = 0; j < BOARD_SIZE; j++) {
      char symbol = board[i][j] == PLAYER_X ? 'X' : (board[i][j] == PLAYER_O ? 'O' : ' ');
      printf("%c ", symbol);
    }
    printf("\n");
  }
}

int check_winner() {
  // Check rows
  for (int i = 0; i < BOARD_SIZE; i++) {
    if (board[i][0] != EMPTY_CELL && board[i][0] == board[i][1] && board[i][1] == board[i][2]) {
      return board[i][0];
    }
  }

  // Check columns
  for (int j = 0; j < BOARD_SIZE; j++) {
    if (board[0][j] != EMPTY_CELL && board[0][j] == board[1][j] && board[1][j] == board[2][j]) {
      return board[0][j];
    }
  }

  // Check diagonals
  if (board[0][0] != EMPTY_CELL && board[0][0] == board[1][1] && board[1][1] == board[2][2]) {
    return board[0][0];
  }
  if (board[0][2] != EMPTY_CELL && board[0][2] == board[1][1] && board[1][1] == board[2][0]) {
    return board[0][2];
  }

  // No winner yet
  return EMPTY_CELL;
}

int make_move(int player, int row, int column) {
  if (board[row][column] != EMPTY_CELL) {
    return -1;  // Invalid move
  }

  board[row][column] = player;
  return 0;  // Move made successfully
}

int minimax(int player, int depth) {
  // Check if the game is over
  int winner = check_winner();
  if (winner == PLAYER_X) {
    return -10 + depth;  // Player X wins
  } else if (winner == PLAYER_O) {
    return 10 - depth;  // Player O wins
  } else if (winner == EMPTY_CELL) {
    int best_score = -2;  // Assume the worst case scenario (loss)
    for (int i = 0; i < BOARD_SIZE; i++) {
      for (int j = 0; j < BOARD_SIZE; j++) {
        if (board[i][j] == EMPTY_CELL) {
          // Try making a move at this cell
          int score = -minimax(3 - player, depth + 1);  // Switch player and increase depth
          if (score > best_score) {
            best_score = score;
          }
          // Undo the move
          board[i][j] = EMPTY_CELL;
        }
      }
    }
    return best_score;
  } else {
    return 0;  // Tie
  }
}

void find_best_move(int player, int *row, int *column) {
  int best_score = -2;
  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      if (board[i][j] == EMPTY_CELL) {
        // Try making a move at this cell
        int score = -minimax(3 - player, 0);  // Switch player and increase depth
        if (score > best_score) {
          best_score = score;
          *row = i;
          *column = j;
        }
        // Undo the move
        board[i][j] = EMPTY_CELL;
      }
    }
  }
}

void play_game() {
  initialize_board();
  current_player = PLAYER_X;

  while (1) {
    // Print the board
    print_board();

    // Get the player's move
    int row, column;
    if (current_player == PLAYER_X) {
      printf("Player X, enter your move (row, column): ");
      scanf("%d %d", &row, &column);
    } else {
      // AI's turn
      find_best_move(current_player, &row, &column);
      printf("AI (Player O) makes a move at (%d, %d)\n", row + 1, column + 1);
    }

    // Make the move
    if (make_move(current_player, row - 1, column - 1) == -1) {
      printf("Invalid move. Try again.\n");
      continue;
    }

    // Check if the game is over
    int winner = check_winner();
    if (winner == PLAYER_X) {
      printf("Player X wins!\n");
      break;
    } else if (winner == PLAYER_O) {
      printf("Player O wins!\n");
      break;
    } else if (winner == EMPTY_CELL) {
      // Continue playing
      current_player = 3 - current_player;  // Switch player
    } else {
      printf("Tie game!\n");
      break;
    }
  }
}

int main() {
  play_game();
  return 0;
}