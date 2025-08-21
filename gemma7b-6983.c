//Gemma-7B DATASET v1.0 Category: Memory Game ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUM 10
#define ROUNDS 5

typedef struct MemoryGame {
  int currentRound;
  int score;
  int targetNumber;
  int memoryArray[MAX_NUM];
} MemoryGame;

void initializeGame(MemoryGame *game);
void playRound(MemoryGame *game);
void calculateScore(MemoryGame *game);

int main() {
  MemoryGame game;
  initializeGame(&game);

  for (int i = 0; i < ROUNDS; i++) {
    playRound(&game);
  }

  calculateScore(&game);

  return 0;
}

void initializeGame(MemoryGame *game) {
  game->currentRound = 1;
  game->score = 0;
  game->targetNumber = rand() % MAX_NUM;
  for (int i = 0; i < MAX_NUM; i++) {
    game->memoryArray[i] = -1;
  }
}

void playRound(MemoryGame *game) {
  int guessNumber = rand() % MAX_NUM;

  if (guessNumber == game->targetNumber) {
    game->memoryArray[game->currentRound - 1] = guessNumber;
    game->score++;
  } else {
    game->memoryArray[game->currentRound - 1] = guessNumber;
  }

  game->currentRound++;
}

void calculateScore(MemoryGame *game) {
  printf("Your final score is: %d\n", game->score);
}