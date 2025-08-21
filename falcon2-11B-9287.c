//Falcon2-11B DATASET v1.0 Category: Bingo Simulator ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main(int argc, char **argv) {
  srand(time(0));
  int bingo[5][5] = {0};
  
  printf("Welcome to the Energetic Bingo Simulator!\n");
  printf("Let's get started!\n\n");
  
  // Fill the bingo card with random numbers
  for (int i = 0; i < 5; i++) {
    for (int j = 0; j < 5; j++) {
      bingo[i][j] = rand() % 25 + 1;
      printf("%2d ", bingo[i][j]);
      if (j == 4) {
        printf("\n");
        j = 0;
      }
    }
  }
  
  printf("\n\nHere is your bingo card:\n");
  for (int i = 0; i < 5; i++) {
    for (int j = 0; j < 5; j++) {
      printf("%2d ", bingo[i][j]);
      if (j == 4) {
        printf("\n");
        j = 0;
      }
    }
  }
  
  printf("\nNow, let's start the game!\n");
  for (int i = 0; i < 5; i++) {
    for (int j = 0; j < 5; j++) {
      printf("%2d ", bingo[i][j]);
      if (j == 4) {
        printf("\n");
        j = 0;
      }
    }
  }
  
  printf("\n\n\n");
  printf("Congratulations, you have won the Energetic Bingo Simulator!\n");
  printf("You can play again by pressing any key.\n");
  
  getchar();
  return 0;
}