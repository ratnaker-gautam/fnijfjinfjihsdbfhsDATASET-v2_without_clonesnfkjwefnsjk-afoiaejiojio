//GEMINI-pro DATASET v1.0 Category: Bingo Simulator ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the bingo card size
#define CARD_SIZE 5

// Define the number of bingo cards to generate
#define NUM_CARDS 10

// Define the range of numbers for the bingo cards
#define MIN_NUM 1
#define MAX_NUM 75

// Create a 2D array to store the bingo cards
int cards[NUM_CARDS][CARD_SIZE][CARD_SIZE];

// Function to generate a random number between min and max
int get_random_number(int min, int max) {
  return (rand() % (max - min + 1)) + min;
}

// Function to generate a bingo card
void generate_bingo_card(int card[CARD_SIZE][CARD_SIZE]) {
  // Initialize the bingo card with zeros
  for (int i = 0; i < CARD_SIZE; i++) {
    for (int j = 0; j < CARD_SIZE; j++) {
      card[i][j] = 0;
    }
  }

  // Generate a random number for each cell in the bingo card
  for (int i = 0; i < CARD_SIZE; i++) {
    for (int j = 0; j < CARD_SIZE; j++) {
      int number = get_random_number(MIN_NUM, MAX_NUM);
      while (card[i][j] == 0) {
        if (!number_exists_in_card(card, number)) {
          card[i][j] = number;
        } else {
          number = get_random_number(MIN_NUM, MAX_NUM);
        }
      }
    }
  }
}

// Function to check if a number exists in a bingo card
int number_exists_in_card(int card[CARD_SIZE][CARD_SIZE], int number) {
  for (int i = 0; i < CARD_SIZE; i++) {
    for (int j = 0; j < CARD_SIZE; j++) {
      if (card[i][j] == number) {
        return 1;
      }
    }
  }

  return 0;
}

// Function to print a bingo card
void print_bingo_card(int card[CARD_SIZE][CARD_SIZE]) {
  for (int i = 0; i < CARD_SIZE; i++) {
    for (int j = 0; j < CARD_SIZE; j++) {
      printf("%d  ", card[i][j]);
    }
    printf("\n");
  }
}

// Function to generate all the bingo cards
void generate_all_bingo_cards() {
  for (int i = 0; i < NUM_CARDS; i++) {
    generate_bingo_card(cards[i]);
  }
}

// Function to print all the bingo cards
void print_all_bingo_cards() {
  for (int i = 0; i < NUM_CARDS; i++) {
    printf("Card %d:\n", i + 1);
    print_bingo_card(cards[i]);
    printf("\n");
  }
}

// Main function
int main() {
  // Seed the random number generator
  srand(time(NULL));

  // Generate all the bingo cards
  generate_all_bingo_cards();

  // Print all the bingo cards
  print_all_bingo_cards();

  return 0;
}