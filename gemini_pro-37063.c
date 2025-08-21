//GEMINI-pro DATASET v1.0 Category: RAM usage monitor ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the maximum number of players
#define MAX_PLAYERS 4

// Define the structure of a player
typedef struct {
  char name[20];
  int RAM;
} Player;

// Define the global array of players
Player players[MAX_PLAYERS];

// Define the function to initialize the game
void initializeGame() {
  // Initialize the random seed
  srand(time(NULL));

  // Create the players
  for (int i = 0; i < MAX_PLAYERS; i++) {
    // Generate a random name for the player
    sprintf(players[i].name, "Player %d", i + 1);

    // Generate a random RAM size for the player
    players[i].RAM = rand() % 10000;
  }
}

// Define the function to play the game
void playGame() {
  // Loop until one player has used all of their RAM
  while (1) {
    // Get the current player
    Player* player = &players[rand() % MAX_PLAYERS];

    // Allocate a random amount of RAM to the player
    int RAM = rand() % 1000;

    // Check if the player has enough RAM to allocate
    if (player->RAM < RAM) {
      // The player has lost the game
      printf("%s has lost the game!\n", player->name);
      return;
    }

    // Allocate the RAM to the player
    player->RAM -= RAM;

    // Print the current RAM usage of all players
    for (int i = 0; i < MAX_PLAYERS; i++) {
      printf("%s: %d\n", players[i].name, players[i].RAM);
    }

    // Sleep for a random amount of time
    sleep(rand() % 5);
  }
}

// Define the main function
int main() {
  // Initialize the game
  initializeGame();

  // Play the game
  playGame();

  return 0;
}