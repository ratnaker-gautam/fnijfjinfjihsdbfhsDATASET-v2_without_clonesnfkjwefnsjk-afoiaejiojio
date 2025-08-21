//GEMINI-pro DATASET v1.0 Category: Bingo Simulator ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_BALLS 75
#define MAX_CARDS 100

// A bingo card has 5 rows and 5 columns.
#define CARD_SIZE 5

// A bingo card is represented as a 2D array of integers.
int cards[MAX_CARDS][CARD_SIZE][CARD_SIZE];

// The bingo balls are stored in an array.
int balls[MAX_BALLS];

// The current ball index.
int ball_index = 0;

// The number of cards that have won.
int winning_cards = 0;

// Function to check if a card has won.
int check_card(int card[CARD_SIZE][CARD_SIZE]) {
  // Check each row.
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

  // Check each column.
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

  // Check each diagonal.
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
    if (card[i][CARD_SIZE - 1 - i] == -1) {
      count2++;
    }
  }
  if (count2 == CARD_SIZE) {
    return 1;
  }

  // No win yet.
  return 0;
}

// Function to play bingo.
void play_bingo() {
  // Initialize the random number generator.
  srand(time(NULL));

  // Generate the bingo balls.
  for (int i = 0; i < MAX_BALLS; i++) {
    balls[i] = i + 1;
  }

  // Shuffle the bingo balls.
  for (int i = 0; i < MAX_BALLS; i++) {
    int j = rand() % MAX_BALLS;
    int temp = balls[i];
    balls[i] = balls[j];
    balls[j] = temp;
  }

  // Generate the bingo cards.
  for (int i = 0; i < MAX_CARDS; i++) {
    for (int j = 0; j < CARD_SIZE; j++) {
      for (int k = 0; k < CARD_SIZE; k++) {
        cards[i][j][k] = 0;
      }
    }
  }

  for (int i = 0; i < MAX_CARDS; i++) {
    for (int j = 0; j < CARD_SIZE; j++) {
      for (int k = 0; k < CARD_SIZE; k++) {
        int number = rand() % MAX_BALLS + 1;
        while (cards[i][j][k] != 0) {
          number = rand() % MAX_BALLS + 1;
        }
        cards[i][j][k] = number;
      }
    }
  }

  // Play the game.
  while (ball_index < MAX_BALLS && winning_cards == 0) {
    // Get the next ball.
    int ball = balls[ball_index++];

    // Mark the ball on the cards.
    for (int i = 0; i < MAX_CARDS; i++) {
      for (int j = 0; j < CARD_SIZE; j++) {
        for (int k = 0; k < CARD_SIZE; k++) {
          if (cards[i][j][k] == ball) {
            cards[i][j][k] = -1;
          }
        }
      }
    }

    // Check for winners.
    for (int i = 0; i < MAX_CARDS; i++) {
      if (check_card(cards[i])) {
        winning_cards++;
      }
    }
  }

  // Print the results.
  if (winning_cards == 0) {
    printf("No winners.\n");
  } else {
    printf("%d winning cards:\n", winning_cards);
    for (int i = 0; i < MAX_CARDS; i++) {
      if (check_card(cards[i])) {
        for (int j = 0; j < CARD_SIZE; j++) {
          for (int k = 0; k < CARD_SIZE; k++) {
            printf("%d ", cards[i][j][k]);
          }
          printf("\n");
        }
        printf("\n");
      }
    }
  }
}

int main() {
  play_bingo();
  return 0;
}