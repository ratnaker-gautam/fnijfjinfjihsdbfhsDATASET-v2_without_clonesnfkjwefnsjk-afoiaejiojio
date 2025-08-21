//LLAMA2-13B DATASET v1.0 Category: Game ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Define some constants and variables
#define PI 3.14159
#define WELCOME_MESSAGE "Welcome to my cheerful C program!"
#define GOODBYE_MESSAGE "Goodbye! Have a fantastic day!"
#define HAPPY_FACE ":) "
#define SAD_FACE ":( "
#define RAINBOW "🌈"

// Function to print a happy message
void print_happy_message() {
  printf("%s%s%s", HAPPY_FACE, WELCOME_MESSAGE, RAINBOW);
}

// Function to print a sad message
void print_sad_message() {
  printf("%s%s%s", SAD_FACE, GOODBYE_MESSAGE, RAINBOW);
}

// Function to roll a dice
int roll_dice() {
  int dice_roll = rand() % 6 + 1;
  return dice_roll;
}

int main() {
  // Print a happy message
  print_happy_message();

  // Roll a dice
  int dice_roll = roll_dice();

  // Print the result of the dice roll
  printf("The dice roll is: %d\n", dice_roll);

  // Print a happy message again
  print_happy_message();

  // Wait for user input
  printf("Press enter to continue...");
  getchar();

  // Print a sad message
  print_sad_message();

  // Wait for user input again
  printf("Press enter to continue...");
  getchar();

  // Print a happy message one last time
  print_happy_message();

  return 0;
}