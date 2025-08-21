//Falcon-180B DATASET v1.0 Category: File handling ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>
#include <stdbool.h>
#include <pthread.h>

#define NUM_PLAYERS 4
#define MAX_LINE_SIZE 256

typedef struct {
    char name[16];
    int score;
} player_t;

player_t players[NUM_PLAYERS];

void *run_game(void *arg) {
    int player_num = (int) arg;
    char input[MAX_LINE_SIZE];
    bool is_running = true;

    printf("Player %d, enter your name:\n", player_num + 1);
    fgets(players[player_num].name, sizeof(players[player_num].name), stdin);

    while (is_running) {
        printf("Player %d, enter your move:\n", player_num + 1);
        fgets(input, MAX_LINE_SIZE, stdin);

        if (strcasecmp(input, "quit") == 0) {
            is_running = false;
        }
    }

    return NULL;
}

int main() {
    pthread_t threads[NUM_PLAYERS];
    int i;

    for (i = 0; i < NUM_PLAYERS; i++) {
        printf("Player %d, enter your name:\n", i + 1);
        fgets(players[i].name, sizeof(players[i].name), stdin);

        pthread_create(&threads[i], NULL, run_game, (void *) i);
    }

    for (i = 0; i < NUM_PLAYERS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}