//Gemma-7B DATASET v1.0 Category: Tic Tac Toe AI ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BOARD_SIZE 3

typedef struct Node {
  int x, y;
  struct Node* next;
} Node;

Node* createNode(int x, int y) {
  Node* node = (Node*)malloc(sizeof(Node));
  node->x = x;
  node->y = y;
  node->next = NULL;
  return node;
}

void playTicTacToe() {
  int board[BOARD_SIZE][BOARD_SIZE] = { { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0, 0 } };
  Node* head = createNode(0, 0);
  int move = 0;
  srand(time(NULL));

  while (!checkWin(board, head) && move < 9) {
    makeMove(board, head, move);
    move++;
  }

  if (checkWin(board, head)) {
    printf("You win!");
  } else if (move == 9) {
    printf("It's a draw!");
  } else {
    printf("The AI wins!");
  }
}

void makeMove(int board[BOARD_SIZE][BOARD_SIZE], Node* head, int move) {
  int x = rand() % BOARD_SIZE;
  int y = rand() % BOARD_SIZE;

  while (board[x][y] != 0) {
    x = rand() % BOARD_SIZE;
    y = rand() % BOARD_SIZE;
  }

  board[x][y] = 2;
  head->x = x;
  head->y = y;
  head = head->next;
}

int checkWin(int board[BOARD_SIZE][BOARD_SIZE], Node* head) {
  int win = 0;

  // Check rows
  for (int r = 0; r < BOARD_SIZE; r++) {
    if (board[head->x][r] == board[head->x][r + 1] && board[head->x][r] == board[head->x][r + 2] && board[head->x][r] != 0) {
      win = 1;
    }
  }

  // Check columns
  for (int c = 0; c < BOARD_SIZE; c++) {
    if (board[c][head->y] == board[c + 1][head->y] && board[c][head->y] == board[c + 2][head->y] && board[c][head->y] != 0) {
      win = 1;
    }
  }

  // Check diagonals
  if (board[head->x][head->y] == board[head->x + 1][head->y + 1] && board[head->x][head->y] == board[head->x + 2][head->y + 2] && board[head->x][head->y] != 0) {
    win = 1;
  }

  return win;
}

int main() {
  playTicTacToe();
  return 0;
}