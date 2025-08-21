//GEMINI-pro DATASET v1.0 Category: Bingo Simulator ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the bingo card size
#define CARD_SIZE 5

// Define the number of bingo cards to generate
#define NUM_CARDS 10

// Define the range of numbers to generate for the bingo cards
#define MIN_NUMBER 1
#define MAX_NUMBER 75

// Define the number of numbers to draw for each bingo card
#define NUM_DRAWS 5

// Create a 2D array to store the bingo cards
int cards[NUM_CARDS][CARD_SIZE][CARD_SIZE];

// Create an array to store the numbers drawn
int drawnNumbers[NUM_DRAWS];

// Function to generate a random number within a given range
int generateRandomNumber(int min, int max) {
  return (rand() % (max - min + 1)) + min;
}

// Function to generate a bingo card
void generateBingoCard(int card[][CARD_SIZE]) {
  // Generate a random number for each cell in the bingo card
  for (int i = 0; i < CARD_SIZE; i++) {
    for (int j = 0; j < CARD_SIZE; j++) {
      card[i][j] = generateRandomNumber(MIN_NUMBER, MAX_NUMBER);
    }
  }
}

// Function to draw a number and add it to the drawnNumbers array
void drawNumber() {
  // Generate a random number within the range of possible numbers
  int number = generateRandomNumber(MIN_NUMBER, MAX_NUMBER);

  // Add the number to the drawnNumbers array
  drawnNumbers[NUM_DRAWS - 1] = number;
}

// Function to check if a bingo card has won
int checkBingoCard(int card[][CARD_SIZE]) {
  // Check for horizontal wins
  for (int i = 0; i < CARD_SIZE; i++) {
    int count = 0;
    for (int j = 0; j < CARD_SIZE; j++) {
      if (card[i][j] == -1) {
        count++;
      }
    }
    if (count == CARD_SIZE) {
      return 1;
    }
  }

  // Check for vertical wins
  for (int i = 0; i < CARD_SIZE; i++) {
    int count = 0;
    for (int j = 0; j < CARD_SIZE; j++) {
      if (card[j][i] == -1) {
        count++;
      }
    }
    if (count == CARD_SIZE) {
      return 1;
    }
  }

  // Check for diagonal wins
  int count1 = 0;
  for (int i = 0; i < CARD_SIZE; i++) {
    if (card[i][i] == -1) {
      count1++;
    }
  }
  if (count1 == CARD_SIZE) {
    return 1;
  }

  int count2 = 0;
  for (int i = 0; i < CARD_SIZE; i++) {
    if (card[i][CARD_SIZE - i - 1] == -1) {
      count2++;
    }
  }
  if (count2 == CARD_SIZE) {
    return 1;
  }

  // No winning patterns found
  return 0;
}

// Function to play a round of bingo
void playBingo() {
  // Generate the bingo cards
  for (int i = 0; i < NUM_CARDS; i++) {
    generateBingoCard(cards[i]);
  }

  // Draw the numbers
  for (int i = 0; i < NUM_DRAWS; i++) {
    drawNumber();
  }

  // Check if any of the bingo cards have won
  for (int i = 0; i < NUM_CARDS; i++) {
    // Check each cell in the bingo card
    for (int j = 0; j < CARD_SIZE; j++) {
      for (int k = 0; k < CARD_SIZE; k++) {
        // If the cell matches a number that has been drawn, mark it as -1
        for (int l = 0; l < NUM_DRAWS; l++) {
          if (cards[i][j][k] == drawnNumbers[l]) {
            cards[i][j][k] = -1;
          }
        }
      }
    }

    // Check if the bingo card has won
    if (checkBingoCard(cards[i])) {
      printf("Bingo! Card %d has won!\n", i + 1);
    }
  }
}

int main() {
  // Seed the random number generator
  srand(time(NULL));

  // Play a round of bingo
  playBingo();

  return 0;
}