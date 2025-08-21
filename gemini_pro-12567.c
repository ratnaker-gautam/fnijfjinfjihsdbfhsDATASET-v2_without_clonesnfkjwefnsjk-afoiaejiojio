//GEMINI-pro DATASET v1.0 Category: Bingo Simulator ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the Bingo card size
#define CARD_SIZE 5

// Define the number of players
#define NUM_PLAYERS 4

// Define the maximum number of balls to draw
#define MAX_BALLS 75

// Define the Bingo card
int card[NUM_PLAYERS][CARD_SIZE][CARD_SIZE];

// Define the array of balls
int balls[MAX_BALLS];

// Define the array of players' scores
int scores[NUM_PLAYERS];

// Function to generate a random number between 1 and 75
int generate_random_number() {
  return (rand() % 75) + 1;
}

// Function to initialize the Bingo card
void initialize_card() {
  for (int i = 0; i < NUM_PLAYERS; i++) {
    for (int j = 0; j < CARD_SIZE; j++) {
      for (int k = 0; k < CARD_SIZE; k++) {
        card[i][j][k] = 0;
      }
    }
  }
}

// Function to fill the Bingo card with random numbers
void fill_card() {
  for (int i = 0; i < NUM_PLAYERS; i++) {
    for (int j = 0; j < CARD_SIZE; j++) {
      for (int k = 0; k < CARD_SIZE; k++) {
        int number = generate_random_number();
        while (card[i][j][k] == number) {
          number = generate_random_number();
        }
        card[i][j][k] = number;
      }
    }
  }
}

// Function to print the Bingo card
void print_card() {
  for (int i = 0; i < NUM_PLAYERS; i++) {
    printf("Player %d's card:\n", i + 1);
    for (int j = 0; j < CARD_SIZE; j++) {
      for (int k = 0; k < CARD_SIZE; k++) {
        printf("%2d ", card[i][j][k]);
      }
      printf("\n");
    }
    printf("\n");
  }
}

// Function to generate the array of balls
void generate_balls() {
  for (int i = 0; i < MAX_BALLS; i++) {
    balls[i] = i + 1;
  }
}

// Function to shuffle the array of balls
void shuffle_balls() {
  for (int i = 0; i < MAX_BALLS; i++) {
    int j = rand() % MAX_BALLS;
    int temp = balls[i];
    balls[i] = balls[j];
    balls[j] = temp;
  }
}

// Function to draw a ball
int draw_ball() {
  static int ball_index = 0;
  return balls[ball_index++];
}

// Function to check if a player has won
int check_win(int player) {
  // Check rows
  for (int i = 0; i < CARD_SIZE; i++) {
    int count = 0;
    for (int j = 0; j < CARD_SIZE; j++) {
      if (card[player][i][j] == 0) {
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
      if (card[player][j][i] == 0) {
        count++;
      }
    }
    if (count == CARD_SIZE) {
      return 1;
    }
  }

  // Check diagonals
  int count1 = 0;
  for (int i = 0; i < CARD_SIZE; i++) {
    if (card[player][i][i] == 0) {
      count1++;
    }
  }
  if (count1 == CARD_SIZE) {
    return 1;
  }

  int count2 = 0;
  for (int i = 0; i < CARD_SIZE; i++) {
    if (card[player][i][CARD_SIZE - 1 - i] == 0) {
      count2++;
    }
  }
  if (count2 == CARD_SIZE) {
    return 1;
  }

  // No win yet
  return 0;
}

// Function to play the Bingo game
void play_game() {
  // Initialize the game
  initialize_card();
  fill_card();
  print_card();
  generate_balls();
  shuffle_balls();

  // Draw balls until a player wins
  int winner = -1;
  int num_balls_drawn = 0;
  while (winner == -1 && num_balls_drawn < MAX_BALLS) {
    int ball = draw_ball();
    printf("Ball %d drawn.\n", ball);

    // Check if any player has won
    for (int i = 0; i < NUM_PLAYERS; i++) {
      for (int j = 0; j < CARD_SIZE; j++) {
        for (int k = 0; k < CARD_SIZE; k++) {
          if (card[i][j][k] == ball) {
            card[i][j][k] = 0;
            scores[i]++;
            if (check_win(i)) {
              winner = i;
              break;
            }
          }
        }
      }
    }

    num_balls_drawn++;
  }

  // Announce the winner
  if (winner == -1) {
    printf("No winner.\n");
  } else {
    printf("Player %d has won!\n", winner + 1);
  }
}

// Main function
int main() {
  // Seed the random number generator
  srand(time(NULL));

  // Play the Bingo game
  play_game();

  return 0;
}