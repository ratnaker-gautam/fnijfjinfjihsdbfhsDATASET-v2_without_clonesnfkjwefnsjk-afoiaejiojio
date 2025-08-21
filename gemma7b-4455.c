//Gemma-7B DATASET v1.0 Category: Bingo Simulator ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>

// Define the bingo card matrix
int card[5][5] = {{0, 0, 0, 0, 0},
                        {0, 0, 0, 0, 0},
                        {0, 0, 0, 0, 0},
                        {0, 0, 0, 0, 0},
                        {0, 0, 0, 0, 0}};

// Define the bingo numbers
int numbers[24] = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24};

// Function to check if a number is on the card
int checkNumber(int number) {
  for (int i = 0; i < 5; i++) {
    for (int j = 0; j < 5; j++) {
      if (card[i][j] == number) {
        return 1;
      }
    }
  }
  return 0;
}

// Function to generate the bingo numbers
void generateNumbers() {
  int i = 0;
  while (i < 24) {
    int number = rand() % 24 + 1;
    if (!checkNumber(number)) {
      card[rand() % 5][rand() % 5] = number;
      i++;
    }
  }
}

// Main game loop
int main() {
  generateNumbers();
  for (int i = 0; i < 24; i++) {
    printf("%d ", numbers[i]);
  }
  printf("\n");
  for (int i = 0; i < 5; i++) {
    for (int j = 0; j < 5; j++) {
      printf("%d ", card[i][j]);
    }
  }
  printf("\n");
  return 0;
}