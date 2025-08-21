//GPT-4o-mini DATASET v1.0 Category: Recursive ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LENGTH 256
#define MAX_PLAYERS 5
#define MAX_ROUNDS 10

typedef struct {
    char name[MAX_LENGTH];
    int score;
} Player;

void intro() {
    printf("\n--- Welcome to The Post-Apocalyptic Game of Survival ---\n");
    printf("In this game, you will navigate through a wasteland, scoring points to survive.\n");
    printf("Form a team of players to aid you in this perilous journey.\n\n");
}

void initPlayers(Player players[], int count) {
    for (int i = 0; i < count; i++) {
        printf("Enter the name of player %d: ", i + 1);
        fgets(players[i].name, MAX_LENGTH, stdin);
        players[i].name[strcspn(players[i].name, "\n")] = '\0'; // Remove newline
        players[i].score = 0;
    }
}

void traverseWasteland(Player *players, int currentRound, int totalRounds) {
    if (currentRound > totalRounds) return;

    printf("\n--- Round %d ---\n", currentRound);
    for (int i = 0; i < MAX_PLAYERS; i++) {
        if (strlen(players[i].name) == 0) continue; // Skip uninitialized players
        int points = rand() % 50; // Random points between 0 and 49
        players[i].score += points; // Add points to player's score
        printf("%s scavenged and earned %d points!\n", players[i].name, points);
    }
    traverseWasteland(players, currentRound + 1, totalRounds); // Recursion
}

void displayFinalScores(Player players[], int count) {
    printf("\n--- Final Scores ---\n");
    for (int i = 0; i < count; i++) {
        if (strlen(players[i].name) == 0) continue; // Skip uninitialized players
        printf("%s: %d points\n", players[i].name, players[i].score);
    }
}

void endGame() {
    printf("\n--- The Survivors ---\n");
    printf("Only the strongest will adapt to the new world.\n");
    printf("Play again if you dare... or fade away into the void.\n");
}

int main() {
    srand(time(NULL)); // Seed the random number generator
    
    intro();
    Player players[MAX_PLAYERS] = {"", 0}; // Initialize players
    initPlayers(players, MAX_PLAYERS);
    
    traverseWasteland(players, 1, MAX_ROUNDS);
    displayFinalScores(players, MAX_PLAYERS);
    
    endGame();
    return 0;
}