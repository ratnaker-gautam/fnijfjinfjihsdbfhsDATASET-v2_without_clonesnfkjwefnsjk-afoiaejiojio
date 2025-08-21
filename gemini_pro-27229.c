//GEMINI-pro DATASET v1.0 Category: Bingo Simulator ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the bingo card size
#define CARD_SIZE 5

// Define the number of balls to draw
#define NUM_BALLS 75

// Define the number of players
#define NUM_PLAYERS 4

// Create a bingo card
int card[CARD_SIZE][CARD_SIZE];

// Create an array of balls
int balls[NUM_BALLS];

// Create an array of players
struct player {
  int score;
  int won;
};
struct player players[NUM_PLAYERS];

// Initialize the bingo card
void init_card() {
  for (int i = 0; i < CARD_SIZE; i++) {
    for (int j = 0; j < CARD_SIZE; j++) {
      card[i][j] = 0;
    }
  }
}

// Generate a random number
int generate_number() {
  return rand() % NUM_BALLS + 1;
}

// Fill the bingo card with random numbers
void fill_card() {
  for (int i = 0; i < CARD_SIZE; i++) {
    for (int j = 0; j < CARD_SIZE; j++) {
      int number;
      do {
        number = generate_number();
      } while (card[i][j] != 0);
      card[i][j] = number;
    }
  }
}

// Print the bingo card
void print_card() {
  for (int i = 0; i < CARD_SIZE; i++) {
    for (int j = 0; j < CARD_SIZE; j++) {
      printf("%d ", card[i][j]);
    }
    printf("\n");
  }
}

// Initialize the balls array
void init_balls() {
  for (int i = 0; i < NUM_BALLS; i++) {
    balls[i] = i + 1;
  }
}

// Shuffle the balls array
void shuffle_balls() {
  for (int i = 0; i < NUM_BALLS; i++) {
    int j = rand() % NUM_BALLS;
    int temp = balls[i];
    balls[i] = balls[j];
    balls[j] = temp;
  }
}

// Draw a ball
int draw_ball() {
  int ball = balls[0];
  for (int i = 0; i < NUM_BALLS - 1; i++) {
    balls[i] = balls[i + 1];
  }
  return ball;
}

// Check if a player has won
int check_win(int player_index) {
  // Check rows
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

  // Check columns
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

  // Check diagonals
  int count1 = 0;
  int count2 = 0;
  for (int i = 0; i < CARD_SIZE; i++) {
    if (card[i][i] == 0) {
      count1++;
    }
    if (card[i][CARD_SIZE - 1 - i] == 0) {
      count2++;
    }
  }
  if (count1 == CARD_SIZE || count2 == CARD_SIZE) {
    return 1;
  }

  return 0;
}

// Play the game
void play_game() {
  // Initialize the game
  init_card();
  fill_card();
  init_balls();
  shuffle_balls();

  // Draw balls until a player wins
  int ball;
  while (1) {
    ball = draw_ball();
    printf("Ball drawn: %d\n", ball);

    // Check each player's card
    for (int i = 0; i < NUM_PLAYERS; i++) {
      // Mark the number on the player's card
      for (int j = 0; j < CARD_SIZE; j++) {
        for (int k = 0; k < CARD_SIZE; k++) {
          if (card[j][k] == ball) {
            card[j][k] = 0;
          }
        }
      }

      // Check if the player has won
      if (check_win(i)) {
        players[i].won = 1;
        printf("Player %d has won!\n", i + 1);
        return;
      }
    }
  }
}

// Main function
int main() {
  // Seed the random number generator
  srand(time(NULL));

  // Play the game
  play_game();

  return 0;
}