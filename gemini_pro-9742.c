//GEMINI-pro DATASET v1.0 Category: Dice Roller ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Knuth's Linear Congruential Generator
unsigned int seed = 0;
unsigned int next() {
  seed = (seed * 22695477 + 1) % 4294967296;
  return seed;
}

// Roll a die
int roll_die() {
  return (next() % 6) + 1;
}

// Roll a set of dice
int roll_dice(int num_dice) {
  int total = 0;
  for (int i = 0; i < num_dice; i++) {
    total += roll_die();
  }
  return total;
}

// Print the results of rolling a set of dice
void print_results(int num_dice, int num_rolls) {
  int rolls[num_rolls];
  for (int i = 0; i < num_rolls; i++) {
    rolls[i] = roll_dice(num_dice);
  }
  printf("Rolling %d dice %d times:\n", num_dice, num_rolls);
  for (int i = 0; i < num_rolls; i++) {
    printf("%d ", rolls[i]);
  }
  printf("\n");
}

int main() {
  // Set the seed for the random number generator
  seed = time(NULL);

  // Roll a set of dice and print the results
  print_results(2, 10);
  print_results(3, 10);
  print_results(4, 10);
  print_results(5, 10);
  print_results(6, 10);

  return 0;
}