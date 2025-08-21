//Falcon-180B DATASET v1.0 Category: Greedy Algorithms ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_SIZE 100

typedef struct {
    char name[MAX_SIZE];
    int score;
} player_t;

int main() {
    int num_players;
    player_t players[MAX_SIZE];
    int i, j;
    char input[MAX_SIZE];
    int score;

    // Initialize all players to zero
    for (i = 0; i < MAX_SIZE; i++) {
        players[i].score = 0;
        strcpy(players[i].name, "");
    }

    // Get number of players
    printf("Enter the number of players: ");
    scanf("%d", &num_players);

    // Get names and initialize scores
    for (i = 0; i < num_players; i++) {
        printf("Enter the name of player %d: ", i+1);
        scanf("%s", input);
        strcpy(players[i].name, input);
        players[i].score = 0;
    }

    // Main game loop
    while (1) {
        // Print scores
        printf("\n");
        for (i = 0; i < num_players; i++) {
            printf("%s: %d\n", players[i].name, players[i].score);
        }

        // Get user input
        printf("Enter your move (1-4): ");
        scanf("%d", &score);

        // Update scores
        for (i = 0; i < num_players; i++) {
            if (i == score-1) {
                players[i].score++;
            } else {
                players[i].score--;
            }
        }

        // Check for winner
        for (i = 0; i < num_players; i++) {
            if (players[i].score == num_players-1) {
                printf("\n%s wins!\n", players[i].name);
                return 0;
            }
        }
    }

    return 0;
}