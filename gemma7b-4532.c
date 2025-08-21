//Gemma-7B DATASET v1.0 Category: Tic Tac Toe AI ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 3

typedef struct Cell {
  int x;
  int y;
  char status;
} Cell;

Cell board[MAX_SIZE][MAX_SIZE] = {{
  {0, 0, ' '},
  {0, 0, ' '},
  {0, 0, ' '}
}};

void initializeBoard() {
  for (int i = 0; i < MAX_SIZE; i++) {
    for (int j = 0; j < MAX_SIZE; j++) {
      board[i][j].x = i;
      board[i][j].y = j;
      board[i][j].status = ' ';
    }
  }
}

int isBoardFull() {
  for (int i = 0; i < MAX_SIZE; i++) {
    for (int j = 0; j < MAX_SIZE; j++) {
      if (board[i][j].status == ' ') {
        return 0;
      }
    }
  }
  return 1;
}

void placeMark(int x, int y, char mark) {
  board[x][y].status = mark;
}

char getWinner() {
  // Check rows
  for (int i = 0; i < MAX_SIZE; i++) {
    if (board[0][i].status == board[1][i].status && board[0][i].status == board[2][i].status && board[0][i].status != ' ') {
      return board[0][i].status;
    }
  }

  // Check columns
  for (int j = 0; j < MAX_SIZE; j++) {
    if (board[j][0].status == board[j][1].status && board[j][0].status == board[j][2].status && board[j][0].status != ' ') {
      return board[j][0].status;
    }
  }

  // Check diagonals
  if (board[0][0].status == board[1][1].status && board[0][0].status == board[2][2].status && board[0][0].status != ' ') {
    return board[0][0].status;
  }

  // If all cells are filled and there is no winner, it's a draw
  return 'D';
}

int main() {
  initializeBoard();

  char currentPlayer = 'X';
  char winner = ' ';

  // Game loop
  while (!winner && !isBoardFull()) {
    int x, y;
    printf("Enter your move (x, y): ");
    scanf("%d %d", &x, &y);

    if (board[x][y].status == ' ') {
      placeMark(x, y, currentPlayer);
      currentPlayer = (currentPlayer == 'X') ? 'O' : 'X';
    } else {
      printf("Invalid move. Please try again.\n");
    }
  }

  // Game over
  winner = getWinner();
  if (winner != ' ') {
    printf("The winner is: %c!\n", winner);
  } else {
    printf("It's a draw!\n");
  }

  return 0;
}