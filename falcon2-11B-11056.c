//Falcon2-11B DATASET v1.0 Category: Table Game ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>

// Define a structure to represent a player
typedef struct {
    int id;
    char name[50];
} Player;

// Function to initialize a player
void initPlayer(Player* player, int id, const char* name) {
    player->id = id;
    strcpy(player->name, name);
}

// Function to display player information
void displayPlayer(const Player* player) {
    printf("ID: %d, Name: %s\n", player->id, player->name);
}

// Function to play the game
void playGame(const Player* player1, const Player* player2) {
    int player1Score = 0;
    int player2Score = 0;

    // Play the game for 10 rounds
    for (int i = 0; i < 10; i++) {
        int player1Choice = (rand() % 2) + 1;
        int player2Choice = (rand() % 2) + 1;

        // Update scores based on the choices
        if (player1Choice == 1) {
            player1Score++;
        } else {
            player2Score++;
        }

        if (player2Choice == 1) {
            player2Score++;
        } else {
            player1Score++;
        }
    }

    // Display the final scores
    printf("Player 1: %d\n", player1Score);
    printf("Player 2: %d\n", player2Score);
}

int main() {
    // Create two players
    Player player1 = {1, "Player 1"};
    Player player2 = {2, "Player 2"};

    // Initialize the players
    initPlayer(&player1, 1, "Player 1");
    initPlayer(&player2, 2, "Player 2");

    // Play the game
    playGame(&player1, &player2);

    return 0;
}