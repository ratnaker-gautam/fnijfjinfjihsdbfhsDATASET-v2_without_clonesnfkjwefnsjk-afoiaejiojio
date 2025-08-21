//Falcon2-11B DATASET v1.0 Category: Table Game ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int win(int player1, int player2) {
  if (player1 == player2)
    return 0;
  else if (player1 == 0 && player2 == 1)
    return 1;
  else if (player1 == 0 && player2 == 2)
    return 2;
  else if (player1 == 1 && player2 == 0)
    return 3;
  else if (player1 == 1 && player2 == 2)
    return 4;
  else if (player1 == 2 && player2 == 0)
    return 5;
  else if (player1 == 2 && player2 == 1)
    return 6;
}

int randomMove() {
  int move = rand() % 7;
  return move;
}

void displayRound(int player1, int player2) {
  printf("Player 1: ");
  switch (player1) {
    case 0:
      printf("Rock\n");
      break;
    case 1:
      printf("Paper\n");
      break;
    case 2:
      printf("Scissors\n");
      break;
  }
  printf("Player 2: ");
  switch (player2) {
    case 0:
      printf("Rock\n");
      break;
    case 1:
      printf("Paper\n");
      break;
    case 2:
      printf("Scissors\n");
      break;
  }
  printf("Winner: ");
  switch (win(player1, player2)) {
    case 0:
      printf("Tie\n");
      break;
    case 1:
      printf("Player 1 wins!\n");
      break;
    case 2:
      printf("Player 2 wins!\n");
      break;
  }
}

int main() {
  int player1, player2;
  srand(time(NULL));
  for (int i = 0; i < 10; i++) {
    player1 = randomMove();
    player2 = randomMove();
    displayRound(player1, player2);
  }
  return 0;
}