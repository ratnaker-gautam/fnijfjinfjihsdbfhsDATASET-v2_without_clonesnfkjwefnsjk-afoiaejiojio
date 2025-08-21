//GEMINI-pro DATASET v1.0 Category: Bingo Simulator ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the bingo card size
#define CARD_SIZE 5

// Define the number of rows and columns in the bingo card
#define ROWS 5
#define COLUMNS 5

// Define the maximum number of balls that can be drawn
#define MAX_BALLS 75

// Declare the bingo card
int card[CARD_SIZE][CARD_SIZE];

// Declare the array of balls
int balls[MAX_BALLS];

// Declare the array of drawn balls
int drawn_balls[MAX_BALLS];

// Declare the number of drawn balls
int num_drawn_balls = 0;

// Initialize the bingo card
void init_card() {
  for (int i = 0; i < CARD_SIZE; i++) {
    for (int j = 0; j < CARD_SIZE; j++) {
      card[i][j] = 0;
    }
  }
}

// Generate the bingo card
void generate_card() {
  // Initialize the random number generator
  srand(time(NULL));

  // Generate the numbers for the bingo card
  for (int i = 0; i < CARD_SIZE; i++) {
    for (int j = 0; j < CARD_SIZE; j++) {
      card[i][j] = rand() % 75 + 1;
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

// Initialize the array of balls
void init_balls() {
  for (int i = 0; i < MAX_BALLS; i++) {
    balls[i] = i + 1;
  }
}

// Shuffle the array of balls
void shuffle_balls() {
  // Initialize the random number generator
  srand(time(NULL));

  // Shuffle the array of balls
  for (int i = 0; i < MAX_BALLS; i++) {
    int j = rand() % MAX_BALLS;
    int temp = balls[i];
    balls[i] = balls[j];
    balls[j] = temp;
  }
}

// Draw a ball
int draw_ball() {
  // Get the next ball from the array of balls
  int ball = balls[num_drawn_balls++];

  // Add the ball to the array of drawn balls
  drawn_balls[num_drawn_balls - 1] = ball;

  return ball;
}

// Check if the ball is on the bingo card
int check_ball(int ball) {
  for (int i = 0; i < CARD_SIZE; i++) {
    for (int j = 0; j < CARD_SIZE; j++) {
      if (card[i][j] == ball) {
        return 1;
      }
    }
  }

  return 0;
}

// Check if the player has won
int check_win() {
  // Check if the player has won horizontally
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

  // Check if the player has won vertically
  for (int j = 0; j < CARD_SIZE; j++) {
    int count = 0;
    for (int i = 0; i < CARD_SIZE; i++) {
      if (card[i][j] == 0) {
        count++;
      }
    }
    if (count == CARD_SIZE) {
      return 1;
    }
  }

  // Check if the player has won diagonally
  int count = 0;
  for (int i = 0; i < CARD_SIZE; i++) {
    if (card[i][i] == 0) {
      count++;
    }
  }
  if (count == CARD_SIZE) {
    return 1;
  }

  count = 0;
  for (int i = 0; i < CARD_SIZE; i++) {
    if (card[i][CARD_SIZE - 1 - i] == 0) {
      count++;
    }
  }
  if (count == CARD_SIZE) {
    return 1;
  }

  return 0;
}

// Play the bingo game
void play_game() {
  // Initialize the bingo card
  init_card();

  // Generate the bingo card
  generate_card();

  // Print the bingo card
  print_card();

  // Initialize the array of balls
  init_balls();

  // Shuffle the array of balls
  shuffle_balls();

  // Draw balls until the player wins
  while (!check_win()) {
    // Draw a ball
    int ball = draw_ball();

    // Check if the ball is on the bingo card
    if (check_ball(ball)) {
      // Mark the ball on the bingo card
      for (int i = 0; i < CARD_SIZE; i++) {
        for (int j = 0; j < CARD_SIZE; j++) {
          if (card[i][j] == ball) {
            card[i][j] = 0;
          }
        }
      }

      // Print the bingo card
      print_card();
    }
  }

  // Print the winning message
  printf("You win!\n");
}

// Main function
int main() {
  // Play the bingo game
  play_game();

  return 0;
}