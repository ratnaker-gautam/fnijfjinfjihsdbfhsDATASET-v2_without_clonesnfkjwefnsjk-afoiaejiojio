//GEMINI-pro DATASET v1.0 Category: Table Game ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define TABLE_SIZE 10
#define MAX_ROLL 12

// Function to roll two dice
int rollDice() {
  return (rand() % 6) + 1 + (rand() % 6) + 1;
}

// Function to move player around the table
int movePlayer(int playerPosition, int roll) {
  return (playerPosition + roll) % TABLE_SIZE;
}

// Function to check if player has won
int checkWin(int playerPosition) {
  return playerPosition == TABLE_SIZE - 1;
}

// Function to print the table
void printTable(int playerPosition) {
  for (int i = 0; i < TABLE_SIZE; i++) {
    if (i == playerPosition) {
      printf("x");
    } else {
      printf(" ");
    }
  }
  printf("\n");
}

int main() {
  // Seed random number generator
  srand(time(NULL));

  // Initialize player position
  int playerPosition = 0;

  // Game loop
  while (!checkWin(playerPosition)) {
    // Roll dice
    int roll = rollDice();

    // Move player
    playerPosition = movePlayer(playerPosition, roll);

    // Print table
    printTable(playerPosition);
  }

  // Print win message
  printf("You win!\n");

  return 0;
}