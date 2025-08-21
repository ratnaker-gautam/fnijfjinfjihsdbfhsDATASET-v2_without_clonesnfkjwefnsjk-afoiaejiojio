//Gemma-7B DATASET v1.0 Category: Bingo Simulator ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUM 25

typedef struct BingoCard {
  int numbers[MAX_NUM];
  int cards[MAX_NUM];
  int wins;
} BingoCard;

BingoCard createBingoCard() {
  BingoCard card;
  card.wins = 0;
  for (int i = 0; i < MAX_NUM; i++) {
    card.numbers[i] = 0;
    card.cards[i] = 0;
  }
  return card;
}

void generateBingoNumbers(BingoCard *card) {
  for (int i = 0; i < MAX_NUM; i++) {
    card->numbers[i] = rand() % MAX_NUM + 1;
  }
}

void markBingoCard(BingoCard *card, int number) {
  for (int i = 0; i < MAX_NUM; i++) {
    if (card->numbers[i] == number) {
      card->cards[i] = 1;
    }
  }
}

int checkBingo(BingoCard *card) {
  for (int i = 0; i < MAX_NUM; i++) {
    if (card->cards[i] == 1) {
      return 1;
    }
  }
  return 0;
}

int main() {
  srand(time(NULL));

  BingoCard card = createBingoCard();
  generateBingoNumbers(&card);

  // Play the game
  for (int i = 0; i < 10; i++) {
    int number = rand() % MAX_NUM + 1;
    markBingoCard(&card, number);

    if (checkBingo(&card)) {
      card.wins++;
      printf("Bingo! You won %d times!\n", card.wins);
    }
  }

  return 0;
}