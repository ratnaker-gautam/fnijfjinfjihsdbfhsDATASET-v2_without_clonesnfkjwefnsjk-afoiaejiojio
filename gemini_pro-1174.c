//GEMINI-pro DATASET v1.0 Category: Checkers Game ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

// Board size
#define SIZE 8

// Player pieces
#define BLACK 'B'
#define WHITE 'W'

// Board
char board[SIZE][SIZE];

// Function to initialize the board
void initBoard() {
  for (int i = 0; i < SIZE; i++) {
    for (int j = 0; j < SIZE; j++) {
      if ((i + j) % 2 == 0) {
        board[i][j] = ' ';
      } else if (i < 3) {
        board[i][j] = BLACK;
      } else if (i > 4) {
        board[i][j] = WHITE;
      } else {
        board[i][j] = ' ';
      }
    }
  }
}

// Function to print the board
void printBoard() {
  printf("  ");
  for (int i = 0; i < SIZE; i++) {
    printf("%d ", i + 1);
  }
  printf("\n");

  for (int i = 0; i < SIZE; i++) {
    printf("%d ", i + 1);
    for (int j = 0; j < SIZE; j++) {
      printf("%c ", board[i][j]);
    }
    printf("\n");
  }
}

// Function to get the player's move
void getMove(char player, int *row, int *col) {
  while (true) {
    printf("Player %c, enter your move (row, column): ", player);
    scanf(" %d %d", row, col);
    if (*row >= 1 && *row <= SIZE && *col >= 1 && *col <= SIZE &&
        board[*row - 1][*col - 1] == player) {
      break;
    } else {
      printf("Invalid move. Try again.\n");
    }
  }
}

// Function to check if a move is valid
bool isValidMove(char player, int row, int col) {
  // Check if the destination square is empty
  if (board[row - 1][col - 1] != ' ') {
    return false;
  }

  // Check if the player's piece is adjacent to the destination square
  if (player == BLACK) {
    if (row - 1 < 0 || col - 1 < 0 || row - 1 > SIZE - 1 || col - 1 > SIZE - 1 ||
        board[row - 1][col - 1] != BLACK) {
      return false;
    }
  } else if (player == WHITE) {
    if (row + 1 < 0 || col - 1 < 0 || row + 1 > SIZE - 1 || col - 1 > SIZE - 1 ||
        board[row + 1][col - 1] != WHITE) {
      return false;
    }
  }

  // Check if the player can capture an opponent's piece
  if (player == BLACK) {
    if (row - 2 >= 0 && col - 2 >= 0 && board[row - 2][col - 2] == WHITE) {
      return true;
    }
  } else if (player == WHITE) {
    if (row + 2 < SIZE && col - 2 >= 0 && board[row + 2][col - 2] == BLACK) {
      return true;
    }
  }

  return false;
}

// Function to make a move
void makeMove(char player, int row, int col) {
  // Move the player's piece to the destination square
  board[row - 1][col - 1] = player;

  // Capture the opponent's piece if possible
  if (player == BLACK) {
    if (row - 2 >= 0 && col - 2 >= 0 && board[row - 2][col - 2] == WHITE) {
      board[row - 2][col - 2] = ' ';
    }
  } else if (player == WHITE) {
    if (row + 2 < SIZE && col - 2 >= 0 && board[row + 2][col - 2] == BLACK) {
      board[row + 2][col - 2] = ' ';
    }
  }
}

// Function to check if the game is over
bool isGameOver() {
  // Check if there are no more valid moves for either player
  bool blackHasMoves = false;
  bool whiteHasMoves = false;
  for (int i = 0; i < SIZE; i++) {
    for (int j = 0; j < SIZE; j++) {
      if (board[i][j] == BLACK) {
        if (isValidMove(BLACK, i + 1, j + 1)) {
          blackHasMoves = true;
        }
      } else if (board[i][j] == WHITE) {
        if (isValidMove(WHITE, i + 1, j + 1)) {
          whiteHasMoves = true;
        }
      }
    }
  }

  // If neither player has any moves, the game is over
  if (!blackHasMoves && !whiteHasMoves) {
    return true;
  }
  return false;
}

// Function to get the winner
char getWinner() {
  int blackCount = 0;
  int whiteCount = 0;
  for (int i = 0; i < SIZE; i++) {
    for (int j = 0; j < SIZE; j++) {
      if (board[i][j] == BLACK) {
        blackCount++;
      } else if (board[i][j] == WHITE) {
        whiteCount++;
      }
    }
  }

  if (blackCount > whiteCount) {
    return BLACK;
  } else if (whiteCount > blackCount) {
    return WHITE;
  } else {
    return 'D';
  }
}

int main() {
  // Initialize the board
  initBoard();

  // Print the board
  printBoard();

  // Loop until the game is over
  while (!isGameOver()) {
    // Get the player's move
    int row, col;
    getMove(BLACK, &row, &col);

    // Check if the move is valid
    if (!isValidMove(BLACK, row, col)) {
      printf("Invalid move. Try again.\n");
      continue;
    }

    // Make the move
    makeMove(BLACK, row, col);

    // Print the board
    printBoard();

    // Check if the game is over
    if (isGameOver()) {
      break;
    }

    // Get the player's move
    getMove(WHITE, &row, &col);

    // Check if the move is valid
    if (!isValidMove(WHITE, row, col)) {
      printf("Invalid move. Try again.\n");
      continue;
    }

    // Make the move
    makeMove(WHITE, row, col);

    // Print the board
    printBoard();
  }

  // Get the winner
  char winner = getWinner();

  // Print the winner
  if (winner == BLACK) {
    printf("Black wins!\n");
  } else if (winner == WHITE) {
    printf("White wins!\n");
  } else {
    printf("Draw!\n");
  }

  return 0;
}