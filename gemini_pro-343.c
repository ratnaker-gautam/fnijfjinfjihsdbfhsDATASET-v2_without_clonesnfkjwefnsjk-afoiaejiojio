//GEMINI-pro DATASET v1.0 Category: Bingo Simulator ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the bingo card size
#define CARD_SIZE 5

// Define the number of bingo cards to generate
#define NUM_CARDS 10

// Define the range of numbers to use for the bingo balls
#define MIN_NUM 1
#define MAX_NUM 75

// Define the bingo card data structure
typedef struct {
  int numbers[CARD_SIZE][CARD_SIZE];
  int marked[CARD_SIZE][CARD_SIZE];
} BingoCard;

// Function to generate a random number between two numbers
int get_random_number(int min, int max) {
  return (rand() % (max - min + 1)) + min;
}

// Function to generate a bingo card
BingoCard generate_card() {
  BingoCard card;

  // Initialize the card with empty spaces
  for (int i = 0; i < CARD_SIZE; i++) {
    for (int j = 0; j < CARD_SIZE; j++) {
      card.numbers[i][j] = 0;
      card.marked[i][j] = 0;
    }
  }

  // Generate a unique random number for each space on the card
  for (int i = 0; i < CARD_SIZE; i++) {
    for (int j = 0; j < CARD_SIZE; j++) {
      int number;
      do {
        number = get_random_number(MIN_NUM, MAX_NUM);
      } while (card.numbers[i][j] != 0 && card.numbers[i][j] != number);
      card.numbers[i][j] = number;
    }
  }

  return card;
}

// Function to print a bingo card
void print_card(BingoCard card) {
  printf("╔═══╤═══╤═══╤═══╤═══╗\n");
  for (int i = 0; i < CARD_SIZE; i++) {
    printf("║ ");
    for (int j = 0; j < CARD_SIZE; j++) {
      printf("%2d ", card.numbers[i][j]);
    }
    printf("║\n");
  }
  printf("╚═══╧═══╧═══╧═══╧═══╝\n");
}

// Function to mark a number on a bingo card
void mark_number(BingoCard *card, int number) {
  for (int i = 0; i < CARD_SIZE; i++) {
    for (int j = 0; j < CARD_SIZE; j++) {
      if (card->numbers[i][j] == number) {
        card->marked[i][j] = 1;
      }
    }
  }
}

// Function to check if a bingo card has won
int check_for_win(BingoCard card) {
  // Check for horizontal wins
  for (int i = 0; i < CARD_SIZE; i++) {
    int count = 0;
    for (int j = 0; j < CARD_SIZE; j++) {
      if (card.marked[i][j]) {
        count++;
      }
    }
    if (count == CARD_SIZE) {
      return 1;
    }
  }

  // Check for vertical wins
  for (int j = 0; j < CARD_SIZE; j++) {
    int count = 0;
    for (int i = 0; i < CARD_SIZE; i++) {
      if (card.marked[i][j]) {
        count++;
      }
    }
    if (count == CARD_SIZE) {
      return 1;
    }
  }

  // Check for diagonal wins
  int count = 0;
  for (int i = 0; i < CARD_SIZE; i++) {
    if (card.marked[i][i]) {
      count++;
    }
  }
  if (count == CARD_SIZE) {
    return 1;
  }

  count = 0;
  for (int i = 0; i < CARD_SIZE; i++) {
    if (card.marked[i][CARD_SIZE - 1 - i]) {
      count++;
    }
  }
  if (count == CARD_SIZE) {
    return 1;
  }

  // No win found
  return 0;
}

// Main function
int main() {
  // Initialize the random number generator
  srand(time(NULL));

  // Generate the bingo cards
  BingoCard cards[NUM_CARDS];
  for (int i = 0; i < NUM_CARDS; i++) {
    cards[i] = generate_card();
    printf("Bingo Card %d:\n", i + 1);
    print_card(cards[i]);
    printf("\n");
  }

  // Draw the bingo balls
  int balls[MAX_NUM - MIN_NUM + 1];
  for (int i = 0; i < MAX_NUM - MIN_NUM + 1; i++) {
    balls[i] = i + MIN_NUM;
  }

  // Shuffle the bingo balls
  for (int i = 0; i < MAX_NUM - MIN_NUM + 1; i++) {
    int j = get_random_number(i, MAX_NUM - MIN_NUM);
    int temp = balls[i];
    balls[i] = balls[j];
    balls[j] = temp;
  }

  // Play the bingo game
  int game_over = 0;
  int winning_card = -1;
  for (int i = 0; i < MAX_NUM - MIN_NUM + 1 && !game_over; i++) {
    // Draw the next bingo ball
    int ball = balls[i];

    // Mark the ball on each bingo card
    for (int j = 0; j < NUM_CARDS; j++) {
      mark_number(&cards[j], ball);
    }

    // Check for a winner
    for (int j = 0; j < NUM_CARDS; j++) {
      if (check_for_win(cards[j])) {
        winning_card = j;
        game_over = 1;
        break;
      }
    }

    // Print the drawn bingo ball
    printf("Bingo ball drawn: %d\n", ball);
  }

  // Announce the winner
  if (winning_card != -1) {
    printf("Congratulations! Bingo Card %d has won!\n", winning_card + 1);
  } else {
    printf("No winner. Game over.\n");
  }

  return 0;
}