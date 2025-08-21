//GEMINI-pro DATASET v1.0 Category: Bingo Simulator ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Bingo card dimensions
#define CARD_WIDTH 5
#define CARD_HEIGHT 5

// Number of bingo cards to generate
#define NUM_CARDS 5

// Maximum number that can appear on a bingo card
#define MAX_NUMBER 75

// Function to generate a random number between min and max
int rand_range(int min, int max) {
  return rand() % (max - min + 1) + min;
}

// Function to print a bingo card
void print_card(int card[CARD_WIDTH][CARD_HEIGHT]) {
  for (int i = 0; i < CARD_HEIGHT; i++) {
    for (int j = 0; j < CARD_WIDTH; j++) {
      printf("%2d ", card[i][j]);
    }
    printf("\n");
  }
  printf("\n");
}

// Function to check if a number is on a bingo card
int check_number(int card[CARD_WIDTH][CARD_HEIGHT], int number) {
  for (int i = 0; i < CARD_HEIGHT; i++) {
    for (int j = 0; j < CARD_WIDTH; j++) {
      if (card[i][j] == number) {
        return 1;
      }
    }
  }
  return 0;
}

// Function to play a round of bingo
void play_round(int cards[NUM_CARDS][CARD_WIDTH][CARD_HEIGHT], int numbers[MAX_NUMBER]) {
  // Generate a random number
  int number = rand_range(1, MAX_NUMBER);

  // Print the number
  printf("Calling number: %d\n", number);

  // Check each card for the number
  for (int i = 0; i < NUM_CARDS; i++) {
    if (check_number(cards[i], number)) {
      printf("Card %d has the number!\n", i + 1);
    }
  }
}

// Function to play a game of bingo
void play_game() {
  // Generate bingo cards
  int cards[NUM_CARDS][CARD_WIDTH][CARD_HEIGHT];
  for (int i = 0; i < NUM_CARDS; i++) {
    for (int j = 0; j < CARD_HEIGHT; j++) {
      for (int k = 0; k < CARD_WIDTH; k++) {
        cards[i][j][k] = rand_range(1, MAX_NUMBER);
      }
    }
  }

  // Print the bingo cards
  for (int i = 0; i < NUM_CARDS; i++) {
    printf("Card %d:\n", i + 1);
    print_card(cards[i]);
  }

  // Generate bingo numbers
  int numbers[MAX_NUMBER];
  for (int i = 0; i < MAX_NUMBER; i++) {
    numbers[i] = 0;
  }

  // Play rounds of bingo until a winner is found
  int round = 0;
  while (round < MAX_NUMBER) {
    play_round(cards, numbers);
    round++;
  }

  // Print the winning card
  printf("The winning card is:\n");
  print_card(cards[0]);
}

int main() {
  // Seed the random number generator
  srand(time(NULL));

  // Play a game of bingo
  play_game();

  return 0;
}