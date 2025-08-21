//GEMINI-pro DATASET v1.0 Category: Dice Roller ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main(void) {
  // Initialize the random number generator
  srand(time(NULL));
  int dice[100];
  for (int i = 0; i < 100; i++) {
    dice[i] = rand() % 6 + 1;
  }
  for (int i = 0; i < 10; i++) {
    for (int j = 0; j < 10; j++) {
      printf("%d ", dice[i * 10 + j]);
    }
    printf("\n");
  }
  int sum = 0;
  for (int i = 0; i < 100; i++) {
    sum += dice[i];
  }
  printf("The sum of all the dice is %d\n", sum);
  int max = dice[0];
  for (int i = 1; i < 100; i++) {
    if (dice[i] > max) {
      max = dice[i];
    }
  }
  printf("The maximum value of any die is %d\n", max);
  int min = dice[0];
  for (int i = 1; i < 100; i++) {
    if (dice[i] < min) {
      min = dice[i];
    }
  }
  printf("The minimum value of any die is %d\n", min);
  int mode = dice[0];
  int modeCount = 1;
  for (int i = 1; i < 100; i++) {
    int count = 0;
    for (int j = 0; j < 100; j++) {
      if (dice[i] == dice[j]) {
        count++;
      }
    }
    if (count > modeCount) {
      mode = dice[i];
      modeCount = count;
    }
  }
  printf("The mode of the dice is %d\n", mode);
  int median = dice[49];
  printf("The median of the dice is %d\n", median);
  return 0;
}