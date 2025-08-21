//Falcon-180B DATASET v1.0 Category: Greedy Algorithms ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>

#define MAX_PLAYERS 4
#define MAX_GAMES 10
#define MAX_SCORE 100

typedef struct {
    char name[20];
    int score;
} Player;

void initialize(Player players[], int num_players) {
    for (int i = 0; i < num_players; i++) {
        players[i].score = 0;
    }
}

void print_scores(Player players[], int num_players) {
    printf("Player Scores:\n");
    for (int i = 0; i < num_players; i++) {
        printf("%s: %d\n", players[i].name, players[i].score);
    }
}

int main() {
    srand(time(NULL));

    // Initialize players
    Player players[MAX_PLAYERS];
    initialize(players, MAX_PLAYERS);

    // Play games
    int num_games = rand() % MAX_GAMES + 1;
    for (int i = 0; i < num_games; i++) {
        int num_players_in_game = rand() % MAX_PLAYERS + 1;
        printf("Game %d:\n", i + 1);
        for (int j = 0; j < num_players_in_game; j++) {
            int player_index = rand() % MAX_PLAYERS;
            printf("%s is playing.\n", players[player_index].name);
        }
        int max_score = rand() % MAX_SCORE + 1;
        for (int k = 0; k < num_players_in_game; k++) {
            int score = rand() % max_score;
            players[k].score += score;
        }
    }

    // Print final scores
    printf("\nFinal Scores:\n");
    print_scores(players, MAX_PLAYERS);

    return 0;
}