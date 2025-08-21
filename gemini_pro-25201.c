//GEMINI-pro DATASET v1.0 Category: Game ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the number of players
#define NUM_PLAYERS 100

// Define the number of games
#define NUM_GAMES 10000

// Define the probability of winning a game
#define WIN_PROB 0.5

// Define the array of players
int players[NUM_PLAYERS];

// Define the array of games
int games[NUM_GAMES];

// Define the main function
int main() {
  // Seed the random number generator
  srand(time(NULL));

  // Initialize the players
  for (int i = 0; i < NUM_PLAYERS; i++) {
    players[i] = 0;
  }

  // Initialize the games
  for (int i = 0; i < NUM_GAMES; i++) {
    games[i] = 0;
  }

  // Play the games
  for (int i = 0; i < NUM_GAMES; i++) {
    // Get the winner of the game
    int winner = rand() % NUM_PLAYERS;

    // Increment the number of wins for the winner
    players[winner]++;

    // Increment the number of games played
    games[i]++;
  }

  // Print the results
  printf("Player\tWins\tGames Played\tWin Probability\n");
  for (int i = 0; i < NUM_PLAYERS; i++) {
    printf("%d\t%d\t%d\t%.2f\n", i, players[i], games[i], (float)players[i] / games[i]);
  }

  return 0;
}