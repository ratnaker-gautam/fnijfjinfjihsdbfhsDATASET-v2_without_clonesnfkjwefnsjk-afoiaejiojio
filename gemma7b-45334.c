//Gemma-7B DATASET v1.0 Category: Bingo Simulator ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the Bingo Card structure
typedef struct BingoCard {
  int numbers[5][5];
  int freeSpaces;
  int winner;
} BingoCard;

// Function to generate a random number between 1 and 90
int generateRandomNumber() {
  return rand() % 90 + 1;
}

// Function to mark a number on the bingo card
void markNumber(BingoCard *card, int number) {
  for (int i = 0; i < 5; i++) {
    for (int j = 0; j < 5; j++) {
      if (card->numbers[i][j] == number) {
        card->numbers[i][j] = -1;
      }
    }
  }
}

// Function to check if a card has won
int checkWin(BingoCard *card) {
  // Check rows
  for (int i = 0; i < 5; i++) {
    if (card->numbers[i][0] == -1 && card->numbers[i][1] == -1 && card->numbers[i][2] == -1 && card->numbers[i][3] == -1 && card->numbers[i][4] == -1) {
      return 1;
    }
  }

  // Check columns
  for (int j = 0; j < 5; j++) {
    if (card->numbers[0][j] == -1 && card->numbers[1][j] == -1 && card->numbers[2][j] == -1 && card->numbers[3][j] == -1 && card->numbers[4][j] == -1) {
      return 1;
    }
  }

  // Check diagonals
  if (card->numbers[0][0] == -1 && card->numbers[1][1] == -1 && card->numbers[2][2] == -1 && card->numbers[3][3] == -1 && card->numbers[4][4] == -1) {
    return 1;
  }

  // Check free spaces
  if (card->freeSpaces == 0) {
    return 1;
  }

  return 0;
}

int main() {
  // Create a bingo card
  BingoCard card;
  card.freeSpaces = 16;
  card.winner = 0;

  // Generate the bingo numbers
  for (int i = 0; i < 25; i++) {
    markNumber(&card, generateRandomNumber());
  }

  // Check if the card has won
  if (checkWin(&card)) {
    card.winner = 1;
    printf("You have won!");
  } else {
    printf("Sorry, you have not won.");
  }

  return 0;
}