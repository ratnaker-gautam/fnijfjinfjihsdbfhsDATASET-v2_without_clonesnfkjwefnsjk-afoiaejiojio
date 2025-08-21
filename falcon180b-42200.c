//Falcon-180B DATASET v1.0 Category: Dice Roller ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Function to generate a random number between 1 and 6
int rollDice() {
  return rand() % 6 + 1;
}

// Function to print the result of a dice roll
void printResult(int result) {
  printf("You rolled a %d!\n", result);
}

int main() {
  // Seed the random number generator with the current time
  srand(time(NULL));

  // Loop until the user decides to quit
  while (1) {
    // Print a menu of options
    printf("Dice Roller Menu:\n");
    printf("1. Roll a single die\n");
    printf("2. Roll multiple dice\n");
    printf("3. Quit\n");

    // Get the user's choice
    int choice;
    scanf("%d", &choice);

    // Handle the user's choice
    switch (choice) {
      case 1:
        // Roll a single die
        int result = rollDice();
        printResult(result);
        break;
      case 2:
        // Roll multiple dice
        int numDice;
        printf("How many dice do you want to roll? ");
        scanf("%d", &numDice);

        // Roll the dice
        int total = 0;
        for (int i = 0; i < numDice; i++) {
          int result = rollDice();
          total += result;
        }

        // Print the total
        printf("You rolled a total of %d!\n", total);
        break;
      case 3:
        // Quit
        printf("Thanks for playing!\n");
        return 0;
      default:
        // Invalid choice
        printf("Invalid choice. Please try again.\n");
        break;
    }
  }

  return 0;
}