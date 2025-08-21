//Gemma-7B DATASET v1.0 Category: Tic Tac Toe AI ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BOARD_SIZE 3

typedef struct Node {
  int data;
  struct Node* next;
} Node;

Node* insertAtTail(Node* head, int data) {
  Node* newNode = (Node*)malloc(sizeof(Node));
  newNode->data = data;
  newNode->next = NULL;

  if (head == NULL) {
    head = newNode;
  } else {
    head->next = newNode;
  }

  return head;
}

int main() {
  // Seed the random number generator
  srand(time(NULL));

  // Create the game board
  int board[BOARD_SIZE][BOARD_SIZE] = {{0, 0, 0},
    {0, 0, 0},
    {0, 0, 0}
  };

  // Create the linked list to store the moves
  Node* moves = NULL;

  // Player's turn
  int playerTurn = 1;

  // Game loop
  while (!isGameOver(board) && movesCount(moves) < BOARD_SIZE * BOARD_SIZE) {
    // Get the move
    int move = getRandomMove(board, moves);

    // Place the move
    placeMove(board, move, playerTurn);

    // Update the moves list
    insertAtTail(moves, move);

    // Switch turns
    playerTurn *= -1;
  }

  // Game over
  if (isGameOver(board)) {
    printf("Congratulations! You won!");
  } else {
    printf("It's a draw!");
  }

  return 0;
}

int isGameOver(int** board) {
  // Check for rows
  for (int i = 0; i < BOARD_SIZE; i++) {
    if (board[0][i] == board[1][i] && board[0][i] == board[2][i] && board[0][i] != 0) {
      return 1;
    }
  }

  // Check for columns
  for (int j = 0; j < BOARD_SIZE; j++) {
    if (board[j][0] == board[j][1] && board[j][0] == board[j][2] && board[j][0] != 0) {
      return 1;
    }
  }

  // Check for diagonals
  if (board[0][0] == board[1][1] && board[0][0] == board[2][2] && board[0][0] != 0) {
    return 1;
  }

  // No winner, it's a draw
  return 0;
}

int movesCount(Node* moves) {
  int count = 0;

  while (moves) {
    count++;
    moves = moves->next;
  }

  return count;
}

int getRandomMove(int** board, Node* moves) {
  // Get a random move
  int move = rand() % BOARD_SIZE * BOARD_SIZE;

  // Check if the move is valid
  while (isValidMove(board, move, moves)) {
    move = rand() % BOARD_SIZE * BOARD_SIZE;
  }

  return move;
}

void placeMove(int** board, int move, int playerTurn) {
  int row = move / BOARD_SIZE;
  int col = move % BOARD_SIZE;

  board[row][col] = playerTurn;
}

int isValidMove(int** board, int move, Node* moves) {
  // Check if the move is within the board bounds
  if (move < 0 || move >= BOARD_SIZE * BOARD_SIZE) {
    return 0;
  }

  // Check if the move has already been made
  if (moves) {
    while (moves) {
      if (moves->data == move) {
        return 0;
      }
      moves = moves->next;
    }
  }

  // Check if the move is valid
  return 1;
}