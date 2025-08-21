//GEMINI-pro DATASET v1.0 Category: Database Indexing System ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PLAYERS 100
#define MAX_NAME_LENGTH 20
#define MAX_INDEX_LENGTH 10

typedef struct {
    char name[MAX_NAME_LENGTH];
    int score;
    char index[MAX_INDEX_LENGTH];
} player_t;

player_t players[MAX_PLAYERS];
int player_count;

int cmp_players(const void *a, const void *b) {
    player_t *player1 = (player_t *)a;
    player_t *player2 = (player_t *)b;

    return strcmp(player1->index, player2->index);
}

int main() {
    // Initialize player count
    player_count = 0;

    // Add some players
    strcpy(players[player_count].name, "Alice");
    players[player_count].score = 100;
    strcpy(players[player_count].index, "A");
    player_count++;

    strcpy(players[player_count].name, "Bob");
    players[player_count].score = 200;
    strcpy(players[player_count].index, "B");
    player_count++;

    strcpy(players[player_count].name, "Carol");
    players[player_count].score = 300;
    strcpy(players[player_count].index, "C");
    player_count++;

    // Sort players by index
    qsort(players, player_count, sizeof(player_t), cmp_players);

    // Print players
    for (int i = 0; i < player_count; i++) {
        printf("%s: %d\n", players[i].index, players[i].score);
    }

    return 0;
}