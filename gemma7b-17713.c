//Gemma-7B DATASET v1.0 Category: Bingo Simulator ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUM_BINGO_CARDS 5
#define MAX_NUM_BALLS 10

typedef struct BingoCard {
  int numbers[ MAX_NUM_BALLS ];
  int numMarked;
} BingoCard;

void generateBingoCard(BingoCard *card) {
  for(int i = 0; i < MAX_NUM_BALLS; i++) {
    card->numbers[i] = rand() % MAX_NUM_BALLS + 1;
  }
  card->numMarked = 0;
}

int main() {
  srand(time(NULL));

  BingoCard cards[ MAX_NUM_BINGO_CARDS ];
  for(int i = 0; i < MAX_NUM_BINGO_CARDS; i++) {
    generateBingoCard(&cards[i]);
  }

  int ballsDrawn = 0;
  int winningCard = -1;
  while(ballsDrawn < MAX_NUM_BALLS && winningCard == -1) {
    int numberDrawn = rand() % MAX_NUM_BALLS + 1;

    for(int i = 0; i < MAX_NUM_BINGO_CARDS; i++) {
      BingoCard *card = &cards[i];
      for(int j = 0; j < MAX_NUM_BALLS; j++) {
        if(card->numbers[j] == numberDrawn) {
          card->numMarked++;
          if(card->numMarked == MAX_NUM_BALLS) {
            winningCard = i;
          }
        }
      }
    }

    ballsDrawn++;
  }

  if(winningCard != -1) {
    printf("Winner: card %d\n", winningCard);
  } else {
    printf("No winner.\n");
  }

  return 0;
}