//Falcon-180B DATASET v1.0 Category: Data structures visualization ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MAX_PLAYERS 10
#define MAX_NAME_LEN 20

typedef struct {
    char name[MAX_NAME_LEN];
    int score;
} Player;

typedef struct {
    Player players[MAX_PLAYERS];
    int num_players;
} GameState;

void init_game(GameState *state) {
    state->num_players = 0;
}

void add_player(GameState *state, char *name) {
    if (state->num_players >= MAX_PLAYERS) {
        printf("Error: Maximum number of players reached.\n");
        return;
    }

    strcpy(state->players[state->num_players].name, name);
    state->players[state->num_players].score = 0;
    state->num_players++;
}

void print_scoreboard(GameState *state) {
    printf("Scoreboard:\n");
    for (int i = 0; i < state->num_players; i++) {
        printf("%d. %s - %d points\n", i+1, state->players[i].name, state->players[i].score);
    }
}

int main() {
    GameState game;
    init_game(&game);

    int choice;
    while (1) {
        printf("1. Add player\n2. Print scoreboard\n3. Exit\n");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                // Add player
                char name[MAX_NAME_LEN];
                printf("Enter player name: ");
                scanf("%s", name);
                add_player(&game, name);
                break;
            case 2:
                // Print scoreboard
                print_scoreboard(&game);
                break;
            case 3:
                // Exit
                return 0;
            default:
                printf("Invalid choice.\n");
        }
    }

    return 0;
}