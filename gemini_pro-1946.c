//GEMINI-pro DATASET v1.0 Category: Sorting ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_PLAYERS 4
#define MAX_NUMBERS 10
#define MAX_NUMBER_SIZE 10

typedef struct {
    char name[20];
    int numbers[MAX_NUMBERS];
    int score;
} player_t;

void print_player(player_t *player) {
    printf("%s: ", player->name);
    for (int i = 0; i < MAX_NUMBERS; i++) {
        printf("%d ", player->numbers[i]);
    }
    printf("\n");
}

int compare_players(const void *a, const void *b) {
    player_t *player1 = (player_t *)a;
    player_t *player2 = (player_t *)b;

    return player2->score - player1->score;
}

int main() {
    // Initialize random number generator
    srand(time(NULL));

    // Create players
    player_t players[MAX_PLAYERS];
    for (int i = 0; i < MAX_PLAYERS; i++) {
        sprintf(players[i].name, "Player %d", i);

        // Generate random numbers
        for (int j = 0; j < MAX_NUMBERS; j++) {
            players[i].numbers[j] = rand() % 100;
        }

        // Calculate score
        players[i].score = 0;
        for (int j = 0; j < MAX_NUMBERS; j++) {
            players[i].score += players[i].numbers[j];
        }
    }

    // Print players
    for (int i = 0; i < MAX_PLAYERS; i++) {
        print_player(&players[i]);
    }

    // Sort players
    qsort(players, MAX_PLAYERS, sizeof(player_t), compare_players);

    // Print sorted players
    printf("Sorted players:\n");
    for (int i = 0; i < MAX_PLAYERS; i++) {
        print_player(&players[i]);
    }

    return 0;
}