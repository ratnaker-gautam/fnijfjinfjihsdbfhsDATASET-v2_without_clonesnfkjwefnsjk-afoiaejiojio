//GEMINI-pro DATASET v1.0 Category: Bingo Simulator ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the bingo card size
#define CARD_SIZE 5

// Define the number of bingo cards to generate
#define NUM_CARDS 10

// Define the bingo numbers range
#define MIN_NUMBER 1
#define MAX_NUMBER 75

// Create a 2D array to represent the bingo cards
int cards[NUM_CARDS][CARD_SIZE][CARD_SIZE];

// Create an array to store the bingo numbers
int numbers[MAX_NUMBER];

// Function to generate a random bingo card
void generate_card(int card[CARD_SIZE][CARD_SIZE]) {
  // Initialize the card with zeros
  for (int i = 0; i < CARD_SIZE; i++) {
    for (int j = 0; j < CARD_SIZE; j++) {
      card[i][j] = 0;
    }
  }

  // Generate random numbers for the card
  for (int i = 0; i < CARD_SIZE; i++) {
    for (int j = 0; j < CARD_SIZE; j++) {
      int number;
      do {
        number = rand() % (MAX_NUMBER - MIN_NUMBER + 1) + MIN_NUMBER;
      } while (card[i][j] == number);
      card[i][j] = number;
    }
  }
}

// Function to generate all the bingo cards
void generate_cards() {
  // Generate each bingo card
  for (int i = 0; i < NUM_CARDS; i++) {
    generate_card(cards[i]);
  }
}

// Function to generate the bingo numbers
void generate_numbers() {
  // Initialize the numbers array with zeros
  for (int i = 0; i < MAX_NUMBER; i++) {
    numbers[i] = 0;
  }

  // Generate random numbers for the array
  for (int i = 0; i < MAX_NUMBER; i++) {
    int number;
    do {
      number = rand() % (MAX_NUMBER - MIN_NUMBER + 1) + MIN_NUMBER;
    } while (numbers[number] == 1);
    numbers[number] = 1;
  }
}

// Function to check if a card has won
int check_card(int card[CARD_SIZE][CARD_SIZE]) {
  // Check each row
  for (int i = 0; i < CARD_SIZE; i++) {
    int count = 0;
    for (int j = 0; j < CARD_SIZE; j++) {
      if (card[i][j] == 0) {
        count++;
      }
    }
    if (count == CARD_SIZE) {
      return 1;
    }
  }

  // Check each column
  for (int i = 0; i < CARD_SIZE; i++) {
    int count = 0;
    for (int j = 0; j < CARD_SIZE; j++) {
      if (card[j][i] == 0) {
        count++;
      }
    }
    if (count == CARD_SIZE) {
      return 1;
    }
  }

  // Check each diagonal
  int count1 = 0;
  int count2 = 0;
  for (int i = 0; i < CARD_SIZE; i++) {
    if (card[i][i] == 0) {
      count1++;
    }
    if (card[i][CARD_SIZE - i - 1] == 0) {
      count2++;
    }
  }
  if (count1 == CARD_SIZE || count2 == CARD_SIZE) {
    return 1;
  }

  // No winner yet
  return 0;
}

// Function to play the bingo game
void play_bingo() {
  // Generate the bingo cards and numbers
  generate_cards();
  generate_numbers();

  // Play the game until a winner is found
  int winner = 0;
  int number_index = 0;
  while (!winner) {
    // Get the next bingo number
    int number = numbers[number_index++];

    // Mark the number on each bingo card
    for (int i = 0; i < NUM_CARDS; i++) {
      for (int j = 0; j < CARD_SIZE; j++) {
        for (int k = 0; k < CARD_SIZE; k++) {
          if (cards[i][j][k] == number) {
            cards[i][j][k] = 0;
          }
        }
      }
    }

    // Check if any of the cards have won
    for (int i = 0; i < NUM_CARDS; i++) {
      if (check_card(cards[i])) {
        winner = 1;
        printf("Card %d has won!\n", i + 1);
        break;
      }
    }
  }
}

int main() {
  // Seed the random number generator
  srand(time(NULL));

  // Play the bingo game
  play_bingo();

  return 0;
}