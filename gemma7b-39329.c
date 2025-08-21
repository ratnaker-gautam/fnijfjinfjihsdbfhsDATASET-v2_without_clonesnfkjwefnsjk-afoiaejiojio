//Gemma-7B DATASET v1.0 Category: Table Game ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>

#define MAX_PLAYER 2

typedef struct Player {
  char name[20];
  int score;
  int hand[5];
} Player;

void dealCards(Player *p) {
  for (int i = 0; i < 5; i++) {
    p->hand[i] = rand() % 13 + 1;
  }
}

int compareHands(Player *a, Player *b) {
  int sumA = 0, sumB = 0;
  for (int i = 0; i < 5; i++) {
    sumA += a->hand[i];
    sumB += b->hand[i];
  }

  if (sumA > sumB) {
    return 1;
  } else if (sumA < sumB) {
    return -1;
  } else {
    return 0;
  }
}

int main() {
  Player players[MAX_PLAYER];
  for (int i = 0; i < MAX_PLAYER; i++) {
    players[i].name[0] = 'A' + i;
    players[i].score = 0;
    dealCards(&players[i]);
  }

  int winner = compareHands(&players[0], &players[1]);
  if (winner == 1) {
    printf("%s won!", players[0].name);
  } else if (winner == -1) {
    printf("%s won!", players[1].name);
  } else {
    printf("It's a draw!");
  }

  return 0;
}