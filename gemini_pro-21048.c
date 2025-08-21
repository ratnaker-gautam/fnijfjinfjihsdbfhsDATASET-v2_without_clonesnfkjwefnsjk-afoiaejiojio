//GEMINI-pro DATASET v1.0 Category: Dice Roller ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
  // Initialize the random number generator
  srand(time(NULL));

  // Set up the dice
  int num_dice = 2;
  int num_sides = 6;
  int dice[num_dice];

  // Roll the dice
  for (int i = 0; i < num_dice; i++) {
    dice[i] = rand() % num_sides + 1;
  }

  // Print the results
  printf("The dice rolled:\n");
  for (int i = 0; i < num_dice; i++) {
    printf("%d ", dice[i]);
  }
  printf("\n");

  // Calculate the sum of the dice
  int sum = 0;
  for (int i = 0; i < num_dice; i++) {
    sum += dice[i];
  }

  // Print the sum of the dice
  printf("The sum of the dice is: %d\n", sum);

  // Calculate the mean of the dice
  float mean = (float)sum / num_dice;

  // Print the mean of the dice
  printf("The mean of the dice is: %.2f\n", mean);

  // Calculate the standard deviation of the dice
  float std_dev = 0;
  for (int i = 0; i < num_dice; i++) {
    std_dev += pow(dice[i] - mean, 2);
  }
  std_dev = sqrt(std_dev / (num_dice - 1));

  // Print the standard deviation of the dice
  printf("The standard deviation of the dice is: %.2f\n", std_dev);

  return 0;
}