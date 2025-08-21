//GEMINI-pro DATASET v1.0 Category: Bingo Simulator ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_PLAYERS 5
#define NUM_BINGO_NUMBERS 75

// Array to store the bingo numbers
int bingoNumbers[NUM_BINGO_NUMBERS];

// Array to store the player's bingo cards
int playerCards[NUM_PLAYERS][5][5];

// Array to store the player's bingo card marks
int playerMarks[NUM_PLAYERS][5][5];

// Function to initialize the bingo game
void initializeBingo() {
  // Initialize the bingo numbers
  for (int i = 0; i < NUM_BINGO_NUMBERS; i++) {
    bingoNumbers[i] = i + 1;
  }

  // Initialize the player's bingo cards
  for (int i = 0; i < NUM_PLAYERS; i++) {
    for (int j = 0; j < 5; j++) {
      for (int k = 0; k < 5; k++) {
        playerCards[i][j][k] = 0;
        playerMarks[i][j][k] = 0;
      }
    }
  }
}

// Function to generate a random bingo number
int generateRandomBingoNumber() {
  int index = rand() % NUM_BINGO_NUMBERS;
  return bingoNumbers[index];
}

// Function to mark a player's bingo card
void markPlayerCard(int player, int number) {
  for (int i = 0; i < 5; i++) {
    for (int j = 0; j < 5; j++) {
      if (playerCards[player][i][j] == number) {
        playerMarks[player][i][j] = 1;
      }
    }
  }
}

// Function to check if a player has won bingo
int checkForBingo(int player) {
  // Check for horizontal wins
  for (int i = 0; i < 5; i++) {
    int count = 0;
    for (int j = 0; j < 5; j++) {
      if (playerMarks[player][i][j] == 1) {
        count++;
      }
    }
    if (count == 5) {
      return 1;
    }
  }

  // Check for vertical wins
  for (int j = 0; j < 5; j++) {
    int count = 0;
    for (int i = 0; i < 5; i++) {
      if (playerMarks[player][i][j] == 1) {
        count++;
      }
    }
    if (count == 5) {
      return 1;
    }
  }

  // Check for diagonal wins
  int count = 0;
  for (int i = 0; i < 5; i++) {
    if (playerMarks[player][i][i] == 1) {
      count++;
    }
  }
  if (count == 5) {
    return 1;
  }

  count = 0;
  for (int i = 0; i < 5; i++) {
    if (playerMarks[player][i][4 - i] == 1) {
      count++;
    }
  }
  if (count == 5) {
    return 1;
  }

  // No bingo yet
  return 0;
}

// Function to play the bingo game
void playBingo() {
  // Initialize the bingo game
  initializeBingo();

  // Generate a random bingo number
  int number = generateRandomBingoNumber();

  // Mark the player's bingo cards
  for (int i = 0; i < NUM_PLAYERS; i++) {
    markPlayerCard(i, number);
  }

  // Check for bingo
  for (int i = 0; i < NUM_PLAYERS; i++) {
    if (checkForBingo(i)) {
      printf("Player %d has won!\n", i + 1);
      return;
    }
  }

  // Play the next round
  playBingo();
}

int main() {
  // Seed the random number generator
  srand(time(NULL));

  // Play the bingo game
  playBingo();

  return 0;
}