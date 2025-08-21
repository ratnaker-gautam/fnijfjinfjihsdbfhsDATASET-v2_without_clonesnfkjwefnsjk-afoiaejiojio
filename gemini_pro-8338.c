//GEMINI-pro DATASET v1.0 Category: Bingo Simulator ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Bingo card dimensions
#define CARD_WIDTH 5
#define CARD_HEIGHT 5

// Number of bingo cards to generate
#define NUM_CARDS 10

// Maximum number to generate
#define MAX_NUMBER 75

// Bingo card structure
typedef struct {
  int numbers[CARD_WIDTH][CARD_HEIGHT];
  int marked[CARD_WIDTH][CARD_HEIGHT];
} BingoCard;

// Function to generate a random number between min and max
int generate_random_number(int min, int max) {
  return min + (rand() % (max - min + 1));
}

// Function to initialize a bingo card
void initialize_bingo_card(BingoCard *card) {
  for (int i = 0; i < CARD_WIDTH; i++) {
    for (int j = 0; j < CARD_HEIGHT; j++) {
      card->numbers[i][j] = 0;
      card->marked[i][j] = 0;
    }
  }
}

// Function to generate a unique bingo card
void generate_unique_bingo_card(BingoCard *card) {
  int numbers[MAX_NUMBER];
  for (int i = 0; i < MAX_NUMBER; i++) {
    numbers[i] = i + 1;
  }

  for (int i = 0; i < CARD_WIDTH; i++) {
    for (int j = 0; j < CARD_HEIGHT; j++) {
      int random_index = generate_random_number(0, MAX_NUMBER - i * CARD_HEIGHT - j);
      card->numbers[i][j] = numbers[random_index];
      for (int k = random_index; k < MAX_NUMBER - i * CARD_HEIGHT - j; k++) {
        numbers[k] = numbers[k + 1];
      }
    }
  }
}

// Function to print a bingo card
void print_bingo_card(BingoCard *card) {
  for (int i = 0; i < CARD_WIDTH; i++) {
    for (int j = 0; j < CARD_HEIGHT; j++) {
      printf("%2d ", card->numbers[i][j]);
    }
    printf("\n");
  }
}

// Function to mark a number on a bingo card
void mark_number(BingoCard *card, int number) {
  for (int i = 0; i < CARD_WIDTH; i++) {
    for (int j = 0; j < CARD_HEIGHT; j++) {
      if (card->numbers[i][j] == number) {
        card->marked[i][j] = 1;
      }
    }
  }
}

// Function to check if a bingo card has won
int check_for_win(BingoCard *card) {
  // Check for horizontal wins
  for (int i = 0; i < CARD_WIDTH; i++) {
    int count = 0;
    for (int j = 0; j < CARD_HEIGHT; j++) {
      if (card->marked[i][j]) {
        count++;
      }
    }
    if (count == CARD_HEIGHT) {
      return 1;
    }
  }

  // Check for vertical wins
  for (int j = 0; j < CARD_HEIGHT; j++) {
    int count = 0;
    for (int i = 0; i < CARD_WIDTH; i++) {
      if (card->marked[i][j]) {
        count++;
      }
    }
    if (count == CARD_WIDTH) {
      return 1;
    }
  }

  // Check for diagonal wins
  int count = 0;
  for (int i = 0; i < CARD_WIDTH; i++) {
    if (card->marked[i][i]) {
      count++;
    }
  }
  if (count == CARD_WIDTH) {
    return 1;
  }

  count = 0;
  for (int i = 0; i < CARD_WIDTH; i++) {
    if (card->marked[i][CARD_WIDTH - i - 1]) {
      count++;
    }
  }
  if (count == CARD_WIDTH) {
    return 1;
  }

  // No win yet
  return 0;
}

// Main function
int main() {
  // Seed the random number generator
  srand(time(NULL));

  // Generate NUM_CARDS bingo cards
  BingoCard cards[NUM_CARDS];
  for (int i = 0; i < NUM_CARDS; i++) {
    initialize_bingo_card(&cards[i]);
    generate_unique_bingo_card(&cards[i]);
  }

  // Print the bingo cards
  printf("Bingo cards:\n");
  for (int i = 0; i < NUM_CARDS; i++) {
    printf("Card %d:\n", i + 1);
    print_bingo_card(&cards[i]);
    printf("\n");
  }

  // Start the bingo game
  int numbers_drawn = 0;
  int winning_card = -1;
  while (winning_card == -1) {
    // Draw a random number
    int number = generate_random_number(1, MAX_NUMBER);

    // Mark the number on all bingo cards
    for (int i = 0; i < NUM_CARDS; i++) {
      mark_number(&cards[i], number);
    }

    // Check if any bingo cards have won
    for (int i = 0; i < NUM_CARDS; i++) {
      if (check_for_win(&cards[i])) {
        winning_card = i;
        break;
      }
    }

    // Increment the number of numbers drawn
    numbers_drawn++;
  }

  // Announce the winning card
  printf("Card %d has won after %d numbers drawn!\n", winning_card + 1, numbers_drawn);

  return 0;
}