//Code Llama-13B DATASET v1.0 Category: Bingo Simulator ; Style: Dennis Ritchie
// Bingo Simulator

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_CARDS 5
#define NUM_BINGO_TILES 25
#define NUM_BINGO_TILES_PER_CARD 5

// Function prototypes
void print_bingo_card(int card[NUM_BINGO_TILES_PER_CARD][NUM_BINGO_TILES_PER_CARD]);
void draw_numbers(int nums[NUM_BINGO_TILES]);
void check_bingo(int card[NUM_BINGO_TILES_PER_CARD][NUM_BINGO_TILES_PER_CARD], int num);

int main() {
  // Initialize random number generator
  srand(time(NULL));

  // Generate random numbers
  int nums[NUM_BINGO_TILES];
  draw_numbers(nums);

  // Create and shuffle bingo cards
  int cards[NUM_CARDS][NUM_BINGO_TILES_PER_CARD][NUM_BINGO_TILES_PER_CARD];
  for (int i = 0; i < NUM_CARDS; i++) {
    for (int j = 0; j < NUM_BINGO_TILES_PER_CARD; j++) {
      for (int k = 0; k < NUM_BINGO_TILES_PER_CARD; k++) {
        cards[i][j][k] = nums[rand() % NUM_BINGO_TILES];
      }
    }
  }

  // Print bingo cards
  for (int i = 0; i < NUM_CARDS; i++) {
    print_bingo_card(cards[i]);
  }

  // Draw numbers and check for bingo
  for (int i = 0; i < NUM_BINGO_TILES; i++) {
    for (int j = 0; j < NUM_CARDS; j++) {
      check_bingo(cards[j], nums[i]);
    }
  }

  return 0;
}

void print_bingo_card(int card[NUM_BINGO_TILES_PER_CARD][NUM_BINGO_TILES_PER_CARD]) {
  for (int i = 0; i < NUM_BINGO_TILES_PER_CARD; i++) {
    for (int j = 0; j < NUM_BINGO_TILES_PER_CARD; j++) {
      printf("%3d ", card[i][j]);
    }
    printf("\n");
  }
  printf("\n");
}

void draw_numbers(int nums[NUM_BINGO_TILES]) {
  for (int i = 0; i < NUM_BINGO_TILES; i++) {
    nums[i] = rand() % NUM_BINGO_TILES;
  }
}

void check_bingo(int card[NUM_BINGO_TILES_PER_CARD][NUM_BINGO_TILES_PER_CARD], int num) {
  for (int i = 0; i < NUM_BINGO_TILES_PER_CARD; i++) {
    for (int j = 0; j < NUM_BINGO_TILES_PER_CARD; j++) {
      if (card[i][j] == num) {
        printf("Bingo! Card %d has %d.\n", i, num);
        return;
      }
    }
  }
}