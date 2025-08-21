//Gemma-7B DATASET v1.0 Category: Tic Tac Toe AI ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BOARD_SIZE 3

typedef struct Node {
  int data;
  struct Node* next;
} Node;

Node* CreateNode(int data) {
  Node* newNode = malloc(sizeof(Node));
  newNode->data = data;
  newNode->next = NULL;
  return newNode;
}

void InsertAtTail(Node** head, int data) {
  Node* newNode = CreateNode(data);
  if (*head == NULL) {
    *head = newNode;
  } else {
    ((*head)->next = newNode);
    *head = newNode;
  }
}

void PlayTicTacToe() {
  int board[BOARD_SIZE][BOARD_SIZE] = {{0, 0, 0},
                                {0, 0, 0},
                                {0, 0, 0}};

  Node* moveList = NULL;

  // Player 1's turn
  int player1Move = rand() % 9;
  board[player1Move / BOARD_SIZE][player1Move % BOARD_SIZE] = 1;
  InsertAtTail(&moveList, player1Move);

  // Player 2's turn
  int player2Move = rand() % 9;
  while (board[player2Move / BOARD_SIZE][player2Move % BOARD_SIZE] == 1) {
    player2Move = rand() % 9;
  }
  board[player2Move / BOARD_SIZE][player2Move % BOARD_SIZE] = 2;
  InsertAtTail(&moveList, player2Move);

  // Check if there is a winner
  int winner = CheckWin(board);

  // If there is no winner, it's a draw
  if (winner == 0) {
    printf("It's a draw!");
  }

  // Print the board
  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      printf("%d ", board[i][j]);
    }
    printf("\n");
  }

  // Free the move list
  FreeMoveList(moveList);
}

void FreeMoveList(Node* head) {
  while (head) {
    Node* nextNode = head->next;
    free(head);
    head = nextNode;
  }
}

int CheckWin(int** board) {
  // Check rows
  for (int i = 0; i < BOARD_SIZE; i++) {
    if (board[0][i] == board[1][i] && board[0][i] == board[2][i] && board[0][i] != 0) {
      return board[0][i];
    }
  }

  // Check columns
  for (int j = 0; j < BOARD_SIZE; j++) {
    if (board[j][0] == board[j][1] && board[j][0] == board[j][2] && board[j][0] != 0) {
      return board[j][0];
    }
  }

  // Check diagonals
  if (board[0][0] == board[1][1] && board[0][0] == board[2][2] && board[0][0] != 0) {
    return board[0][0];
  }

  // If there is no winner, it's a draw
  return 0;
}

int main() {
  PlayTicTacToe();
  return 0;
}