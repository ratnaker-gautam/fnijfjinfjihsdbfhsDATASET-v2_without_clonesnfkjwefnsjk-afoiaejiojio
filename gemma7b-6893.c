//Gemma-7B DATASET v1.0 Category: Tic Tac Toe AI ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BOARD_SIZE 3

typedef struct Node {
  int x, y;
  struct Node* next;
} Node;

Node* newNode(int x, int y) {
  Node* newNode = malloc(sizeof(Node));
  newNode->x = x;
  newNode->y = y;
  newNode->next = NULL;
  return newNode;
}

void playGame() {
  // Initialize the board
  Node** board = malloc(sizeof(Node*) * BOARD_SIZE);
  for (int i = 0; i < BOARD_SIZE; i++) {
    board[i] = NULL;
  }

  // Place the first move randomly
  srand(time(NULL));
  int r = rand() % BOARD_SIZE;
  board[r] = newNode(r, 0);

  // Game loop
  int gameWon = 0;
  while (!gameWon) {
    // Get the player's move
    int moveX, moveY;
    printf("Enter move (x, y): ");
    scanf("%d %d", &moveX, &moveY);

    // Check if the move is valid
    if (board[moveX] == NULL) {
      printf("Invalid move.\n");
      continue;
    }

    // Place the player's move
    board[moveX] = newNode(moveX, moveY);

    // Check if the player has won
    gameWon = checkWin(board);

    // If the game is not over, make the AI's move
    if (!gameWon) {
      makeAiMove(board);
    }
  }

  // Print the winner
  printf("Winner: %s\n", board[0]->x == 0 ? "Player" : "AI");

  // Free the memory
  free(board);
}

void makeAiMove(Node** board) {
  // Find the best move
  int bestMoveX = -1;
  int bestMoveY = -1;
  int maxScore = -1;
  for (int x = 0; x < BOARD_SIZE; x++) {
    for (int y = 0; y < BOARD_SIZE; y++) {
      if (board[x] == NULL) {
        int score = evaluateMove(board, x, y);
        if (score > maxScore) {
          maxScore = score;
          bestMoveX = x;
          bestMoveY = y;
        }
      }
    }
  }

  // Make the move
  board[bestMoveX] = newNode(bestMoveX, bestMoveY);
}

int checkWin(Node** board) {
  // Check rows
  for (int x = 0; x < BOARD_SIZE; x++) {
    if (board[x]->x == board[x + 1]->x && board[x + 1]->x == board[x + 2]->x) {
      return 1;
    }
  }

  // Check columns
  for (int y = 0; y < BOARD_SIZE; y++) {
    if (board[0]->y == board[1]->y && board[1]->y == board[2]->y) {
      return 1;
    }
  }

  // Check diagonals
  if (board[0]->x == board[1]->x && board[1]->x == board[2]->x) {
    return 1;
  }

  // If all moves have been made, it's a draw
  return 0;
}

int evaluateMove(Node** board, int x, int y) {
  // Calculate the number of moves the player has made
  int numMoves = countMoves(board);

  // If the player has won, return a high score
  if (checkWin(board)) {
    return numMoves + 10;
  }

  // If the player has not won, but has made a lot of moves, return a low score
  else if (numMoves > 4) {
    return -numMoves;
  }

  // Otherwise, return a neutral score
  else {
    return 0;
  }
}

int countMoves(Node** board) {
  int numMoves = 0;
  for (int x = 0; x < BOARD_SIZE; x++) {
    for (int y = 0; y < BOARD_SIZE; y++) {
      if (board[x] && board[x]->x == x && board[x]->y == y) {
        numMoves++;
      }
    }
  }
  return numMoves;
}

int main() {
  playGame();
  return 0;
}