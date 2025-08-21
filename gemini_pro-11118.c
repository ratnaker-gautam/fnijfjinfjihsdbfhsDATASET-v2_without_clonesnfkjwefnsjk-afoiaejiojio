//GEMINI-pro DATASET v1.0 Category: Bingo Simulator ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BOARD_SIZE 5
#define NUM_CALLS 75
#define MAX_NUM_WINNERS 4

typedef struct {
  int numbers[BOARD_SIZE * BOARD_SIZE];
  int marked[BOARD_SIZE * BOARD_SIZE];
} BingoBoard;

void initializeBoard(BingoBoard *board) {
  for (int i = 0; i < BOARD_SIZE * BOARD_SIZE; i++) {
    board->numbers[i] = 0;
    board->marked[i] = 0;
  }
}

void printBoard(BingoBoard *board) {
  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      if (board->marked[i * BOARD_SIZE + j] == 1) {
        printf("[X] ");
      } else {
        printf("[%2d] ", board->numbers[i * BOARD_SIZE + j]);
      }
    }
    printf("\n");
  }
}

int checkBingo(BingoBoard *board) {
  // Check rows
  for (int i = 0; i < BOARD_SIZE; i++) {
    int count = 0;
    for (int j = 0; j < BOARD_SIZE; j++) {
      if (board->marked[i * BOARD_SIZE + j] == 1) {
        count++;
      }
    }
    if (count == BOARD_SIZE) {
      return 1;
    }
  }

  // Check columns
  for (int i = 0; i < BOARD_SIZE; i++) {
    int count = 0;
    for (int j = 0; j < BOARD_SIZE; j++) {
      if (board->marked[j * BOARD_SIZE + i] == 1) {
        count++;
      }
    }
    if (count == BOARD_SIZE) {
      return 1;
    }
  }

  // Check diagonals
  int count1 = 0;
  for (int i = 0; i < BOARD_SIZE; i++) {
    if (board->marked[i * BOARD_SIZE + i] == 1) {
      count1++;
    }
  }
  if (count1 == BOARD_SIZE) {
    return 1;
  }

  int count2 = 0;
  for (int i = 0; i < BOARD_SIZE; i++) {
    if (board->marked[(BOARD_SIZE - i - 1) * BOARD_SIZE + i] == 1) {
      count2++;
    }
  }
  if (count2 == BOARD_SIZE) {
    return 1;
  }

  // No bingo yet
  return 0;
}

int main() {
  // Initialize the random number generator
  srand(time(NULL));

  // Create a Bingo board
  BingoBoard board;
  initializeBoard(&board);

  // Generate the Bingo numbers
  int numbers[NUM_CALLS];
  for (int i = 0; i < NUM_CALLS; i++) {
    int num;
    do {
      num = rand() % (BOARD_SIZE * BOARD_SIZE * 2) + 1;
    } while (numbers[num] == 1);
    numbers[num] = 1;
  }

  // Play the Bingo game
  int winners[MAX_NUM_WINNERS] = {0};
  int numWinners = 0;
  for (int i = 0; i < NUM_CALLS && numWinners < MAX_NUM_WINNERS; i++) {
    // Get the next Bingo number
    int num = 0;
    while (num == 0) {
      num = rand() % (BOARD_SIZE * BOARD_SIZE * 2) + 1;
    }

    // Mark the number on the board
    for (int j = 0; j < BOARD_SIZE * BOARD_SIZE; j++) {
      if (board.numbers[j] == num) {
        board.marked[j] = 1;
      }
    }

    // Check for Bingo
    if (checkBingo(&board) == 1) {
      winners[numWinners++] = i;
    }

    // Print the Bingo board
    printf("Bingo Board:\n");
    printBoard(&board);

    // Print the Bingo number
    printf("Bingo number: %d\n", num);

    // Check for any winners
    if (numWinners > 0) {
      printf("We have %d winner(s):\n", numWinners);
      for (int j = 0; j < numWinners; j++) {
        printf("Player %d won after %d calls\n", j + 1, winners[j]);
      }
    }
  }

  // No winners
  if (numWinners == 0) {
    printf("No winners this time!\n");
  }

  return 0;
}