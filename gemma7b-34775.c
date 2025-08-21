//Gemma-7B DATASET v1.0 Category: Bingo Simulator ; Style: careful
#include <stdio.h>
#include <stdlib.h>

#define MAX 5

typedef struct BingoCard {
  int numbers[MAX];
  int freeSpaces;
} BingoCard;

void generateBingoCard(BingoCard *card) {
  for (int i = 0; i < MAX; i++) {
    card->numbers[i] = rand() % 90 + 1;
  }
  card->freeSpaces = MAX - 1;
}

int main() {
  BingoCard card;
  generateBingoCard(&card);

  // Print the bingo card
  for (int i = 0; i < MAX; i++) {
    printf("%d ", card.numbers[i]);
  }
  printf("\n");

  // Simulate bingo drawing
  for (int i = 0; i < 10; i++) {
    int numberDrawn = rand() % 90 + 1;

    // Check if the number is on the card
    for (int j = 0; j < MAX; j++) {
      if (card.numbers[j] == numberDrawn) {
        card.freeSpaces--;
      }
    }

    // Print the number drawn
    printf("%d ", numberDrawn);
  }

  // Check if the player has won
  if (card.freeSpaces == 0) {
    printf("You have won!");
  } else {
    printf("You have not won.");
  }

  return 0;
}