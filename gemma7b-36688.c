//Gemma-7B DATASET v1.0 Category: Tic Tac Toe AI ; Style: mind-bending
#include <stdlib.h>
#include <stdio.h>
#include <time.h>

#define BOARD_SIZE 3
#define MOVE_LIMIT 9

typedef struct Node {
  int x;
  int y;
  struct Node* next;
} Node;

Node* createNode(int x, int y) {
  Node* newNode = malloc(sizeof(Node));
  newNode->x = x;
  newNode->y = y;
  newNode->next = NULL;
  return newNode;
}

void insertMove(Node* head, int x, int y) {
  Node* newNode = createNode(x, y);
  if (head == NULL) {
    head = newNode;
  } else {
    Node* current = head;
    while (current->next) {
      current = current->next;
    }
    current->next = newNode;
  }
}

int getRandomMove(Node* head) {
  srand(time(NULL));
  int move = rand() % MOVE_LIMIT;
  Node* current = head;
  while (current) {
    if (current->x == move && current->y == 0) {
      return move;
    }
    current = current->next;
  }
  return -1;
}

int main() {
  Node* moves = NULL;
  int gameBoard[BOARD_SIZE][BOARD_SIZE] = {{0, 0, 0},
    {0, 0, 0},
    {0, 0, 0}
  };

  // Play the game
  while (1) {
    int move = getRandomMove(moves);
    if (move != -1) {
      insertMove(moves, move, 1);
      gameBoard[move / BOARD_SIZE][move % BOARD_SIZE] = 1;
    } else {
      break;
    }
  }

  return 0;
}