//GEMINI-pro DATASET v1.0 Category: Tic Tac Toe AI ; Style: Claude Shannon
#include <stdlib.h>
#include <stdio.h>

char empty = ' ';
char player1 = 'X';
char player2 = 'O';

int boardSize = 3;

void initializeBoard(char board[][boardSize]) {
  for (int i = 0; i < boardSize; i++) {
    for (int j = 0; j < boardSize; j++) {
      board[i][j] = empty;
    }
  }
}

void printBoard(char board[][boardSize]) {
  for (int i = 0; i < boardSize; i++) {
    for (int j = 0; j < boardSize; j++) {
      printf("%c ", board[i][j]);
    }
    printf("\n");
  }
}

int checkWin(char board[][boardSize], char player) {
  // Check rows
  for (int i = 0; i < boardSize; i++) {
    if (board[i][0] == player && board[i][1] == player && board[i][2] == player) {
      return 1;
    }
  }

  // Check columns
  for (int j = 0; j < boardSize; j++) {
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

int minimax(char board[][boardSize], int depth, char player) {
  // Check if game is over
  int winner = checkWin(board, player1);
  if (winner == 1) {
    return 1;
  }
  winner = checkWin(board, player2); 
  if (winner == 1) {
    return -1;
  }

  // Check if board is full
  int full = 1;
  for (int i = 0; i < boardSize; i++) {
    for (int j = 0; j < boardSize; j++) {
      if (board[i][j] == empty) {
        full = 0;
        break;
      }
    }
  }
  if (full == 1) {
    return 0;
  }

  // Iterate through all possible moves
  int bestScore = -2;
  for (int i = 0; i < boardSize; i++) {
    for (int j = 0; j < boardSize; j++) {
      if (board[i][j] == empty) {
        // Make move
        board[i][j] = player;

        // Recursively call minimax
        int score = minimax(board, depth + 1, player == player1 ? player2 : player1);

        // Undo move
        board[i][j] = empty;

        // Update best score
        if (player == player1) {
          bestScore = fmax(bestScore, score);
        } else {
          bestScore = fmin(bestScore, score);
        }
      }
    }
  }

  return bestScore;
}

int getComputerMove(char board[][boardSize]) {
  // Initialize best move to -1
  int bestMove = -1;

  // Iterate through all possible moves
  int bestScore = -2;
  for (int i = 0; i < boardSize; i++) {
    for (int j = 0; j < boardSize; j++) {
      if (board[i][j] == empty) {
        // Make move
        board[i][j] = player2;

        // Recursively call minimax
        int score = minimax(board, 0, player1);

        // Undo move
        board[i][j] = empty;

        // Update best move if necessary
        if (score > bestScore) {
          bestScore = score;
          bestMove = i * boardSize + j;
        }
      }
    }
  }

  return bestMove;
}

int main() {
  // Initialize board
  char board[boardSize][boardSize];
  initializeBoard(board);

  // Print board
  printBoard(board);

  // Get player input
  int player1Move;
  printf("Enter your move (0-8): ");
  scanf("%d", &player1Move);

  // Convert player input to 2D coordinates
  int row = player1Move / 3;
  int col = player1Move % 3;

  // Make player move
  board[row][col] = player1;

  // Print board
  printBoard(board);

  // Get computer move
  int computerMove = getComputerMove(board);

  // Convert computer move to 2D coordinates
  row = computerMove / 3;
  col = computerMove % 3;

  // Make computer move
  board[row][col] = player2;

  // Print board
  printBoard(board);

  // Check if game is over
  int winner = checkWin(board, player1);
  if (winner == 1) {
    printf("Player 1 wins!\n");
  } else {
    winner = checkWin(board, player2);
    if (winner == 1) {
      printf("Player 2 wins!\n");
    } else {
      printf("Tie!\n");
    }
  }

  return 0;
}