//GEMINI-pro DATASET v1.0 Category: Table Game ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Constants
#define NUM_ROWS 6
#define NUM_COLS 7

// Data types
typedef struct {
  int value;
  char suit;
} Card;

typedef struct {
  Card cards[NUM_ROWS][NUM_COLS];
} Table;

// Prototypes
void print_table(Table* table);
int check_for_win(Table* table);
void clear_table(Table* table);
void deal_cards(Table* table);

// Main function
int main() {
  // Seed the random number generator
  srand(time(NULL));

  // Create the table
  Table table;

  // Initialize the table
  clear_table(&table);

  // Deal the cards
  deal_cards(&table);

  // Print the table
  print_table(&table);

  // Check for a win
  int win = check_for_win(&table);

  // Print the result
  if (win) {
    printf("You win!\n");
  } else {
    printf("You lose!\n");
  }

  return 0;
}

// Prints the table to the console
void print_table(Table* table) {
  for (int i = 0; i < NUM_ROWS; i++) {
    for (int j = 0; j < NUM_COLS; j++) {
      printf("%d%c ", table->cards[i][j].value, table->cards[i][j].suit);
    }
    printf("\n");
  }
}

// Checks for a win
int check_for_win(Table* table) {
  // Check for horizontal wins
  for (int i = 0; i < NUM_ROWS; i++) {
    int count = 0;
    for (int j = 0; j < NUM_COLS; j++) {
      if (table->cards[i][j].value == table->cards[i][0].value) {
        count++;
      }
    }
    if (count == NUM_COLS) {
      return 1;
    }
  }

  // Check for vertical wins
  for (int i = 0; i < NUM_COLS; i++) {
    int count = 0;
    for (int j = 0; j < NUM_ROWS; j++) {
      if (table->cards[j][i].value == table->cards[0][i].value) {
        count++;
      }
    }
    if (count == NUM_ROWS) {
      return 1;
    }
  }

  // Check for diagonal wins
  int count1 = 0;
  for (int i = 0; i < NUM_ROWS; i++) {
    if (table->cards[i][i].value == table->cards[0][0].value) {
      count1++;
    }
  }
  if (count1 == NUM_ROWS) {
    return 1;
  }

  int count2 = 0;
  for (int i = 0; i < NUM_ROWS; i++) {
    if (table->cards[i][NUM_COLS - 1 - i].value == table->cards[0][NUM_COLS - 1].value) {
      count2++;
    }
  }
  if (count2 == NUM_ROWS) {
    return 1;
  }

  // No win found
  return 0;
}

// Clears the table
void clear_table(Table* table) {
  for (int i = 0; i < NUM_ROWS; i++) {
    for (int j = 0; j < NUM_COLS; j++) {
      table->cards[i][j].value = 0;
      table->cards[i][j].suit = ' ';
    }
  }
}

// Deals the cards
void deal_cards(Table* table) {
  // Create a deck of cards
  Card deck[NUM_ROWS * NUM_COLS];
  for (int i = 0; i < NUM_ROWS * NUM_COLS; i++) {
    deck[i].value = i % 13 + 1;
    deck[i].suit = "SHCD"[i / 13];
  }

  // Shuffle the deck
  for (int i = 0; i < NUM_ROWS * NUM_COLS; i++) {
    int j = rand() % (NUM_ROWS * NUM_COLS);
    Card temp = deck[i];
    deck[i] = deck[j];
    deck[j] = temp;
  }

  // Deal the cards
  int index = 0;
  for (int i = 0; i < NUM_ROWS; i++) {
    for (int j = 0; j < NUM_COLS; j++) {
      table->cards[i][j] = deck[index++];
    }
  }
}