//GEMINI-pro DATASET v1.0 Category: Dice Roller ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the dice sides
#define DICE_SIDES 6

// Define the maximum number of rolls
#define MAX_ROLLS 100

// Define the minimum number of rolls
#define MIN_ROLLS 1

// Define the minimum value of a roll
#define MIN_ROLL_VALUE 1

// Define the maximum value of a roll
#define MAX_ROLL_VALUE 6

// Define the array to store the rolls
int rolls[MAX_ROLLS];

// Function to generate a random number
int rand_num(int min, int max) {
  return (rand() % (max - min + 1)) + min;
}

// Function to roll the dice
int roll_dice() {
  return rand_num(MIN_ROLL_VALUE, MAX_ROLL_VALUE);
}

// Function to print the rolls
void print_rolls() {
  for (int i = 0; i < MAX_ROLLS; i++) {
    printf("%d ", rolls[i]);
  }
  printf("\n");
}

// Function to calculate the average of the rolls
float avg_rolls() {
  float sum = 0;
  for (int i = 0; i < MAX_ROLLS; i++) {
    sum += rolls[i];
  }
  return sum / MAX_ROLLS;
}

// Function to calculate the standard deviation of the rolls
float std_dev_rolls() {
  float sum = 0;
  for (int i = 0; i < MAX_ROLLS; i++) {
    sum += pow(rolls[i] - avg_rolls(), 2);
  }
  return sqrt(sum / (MAX_ROLLS - 1));
}

// Function to main
int main() {
  // Set the random seed
  srand(time(NULL));

  // Roll the dice
  for (int i = 0; i < MAX_ROLLS; i++) {
    rolls[i] = roll_dice();
  }

  // Print the rolls
  printf("Rolls: ");
  print_rolls();

  // Calculate the average of the rolls
  printf("Average: %.2f\n", avg_rolls());

  // Calculate the standard deviation of the rolls
  printf("Standard deviation: %.2f\n", std_dev_rolls());

  return 0;
}