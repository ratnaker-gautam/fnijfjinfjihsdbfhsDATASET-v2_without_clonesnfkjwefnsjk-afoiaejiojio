//GEMINI-pro DATASET v1.0 Category: Bingo Simulator ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Bingo card dimensions
#define CARD_WIDTH 5
#define CARD_HEIGHT 5

// Number of balls to draw
#define NUM_BALLS 75

// Function to print the bingo card
void print_card(int card[CARD_WIDTH][CARD_HEIGHT]) {
  for (int i = 0; i < CARD_HEIGHT; i++) {
    for (int j = 0; j < CARD_WIDTH; j++) {
      printf("%2d ", card[i][j]);
    }
    printf("\n");
  }
}

// Function to check if a number is on the bingo card
int check_card(int card[CARD_WIDTH][CARD_HEIGHT], int num) {
  for (int i = 0; i < CARD_HEIGHT; i++) {
    for (int j = 0; j < CARD_WIDTH; j++) {
      if (card[i][j] == num) {
        return 1;
      }
    }
  }
  return 0;
}

// Function to draw a random number
int draw_number() {
  return (rand() % NUM_BALLS) + 1;
}

// Function to play the bingo game
void play_bingo() {
  // Create a bingo card
  int card[CARD_WIDTH][CARD_HEIGHT];
  for (int i = 0; i < CARD_HEIGHT; i++) {
    for (int j = 0; j < CARD_WIDTH; j++) {
      card[i][j] = draw_number();
    }
  }

  // Print the bingo card
  printf("Your bingo card:\n");
  print_card(card);

  // Draw numbers until someone wins
  int num_drawn = 0;
  int winner = 0;
  while (!winner) {
    // Draw a number
    int num = draw_number();

    // Check if the number is on the card
    if (check_card(card, num)) {
      // Mark the number on the card
      for (int i = 0; i < CARD_HEIGHT; i++) {
        for (int j = 0; j < CARD_WIDTH; j++) {
          if (card[i][j] == num) {
            card[i][j] = -1;
          }
        }
      }

      // Check if the player has won
      int bingo = 1;
      for (int i = 0; i < CARD_HEIGHT; i++) {
        int row_bingo = 1;
        int col_bingo = 1;
        for (int j = 0; j < CARD_WIDTH; j++) {
          if (card[i][j] != -1) {
            row_bingo = 0;
          }
          if (card[j][i] != -1) {
            col_bingo = 0;
          }
        }
        bingo &= row_bingo || col_bingo;
      }

      if (bingo) {
        winner = 1;
      }
    }

    // Print the number that was drawn
    printf("Number drawn: %d\n", num);

    // Print the updated card
    print_card(card);

    num_drawn++;
  }

  // Print the winning message
  printf("Congratulations! You won in %d draws!\n", num_drawn);
}

int main() {
  // Seed the random number generator
  srand(time(NULL));

  // Play the bingo game
  play_bingo();

  return 0;
}