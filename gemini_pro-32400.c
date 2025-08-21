//GEMINI-pro DATASET v1.0 Category: Browser Plugin ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_PLAYERS 4
#define MAX_NAME_LENGTH 32
#define MAX_MESSAGE_LENGTH 256

typedef struct {
    char name[MAX_NAME_LENGTH];
    int x;
    int y;
} player_t;

typedef struct {
    player_t players[MAX_PLAYERS];
    int num_players;
} game_state_t;

void init_game_state(game_state_t *game_state) {
    game_state->num_players = 0;
}

void add_player(game_state_t *game_state, char *name) {
    strcpy(game_state->players[game_state->num_players].name, name);
    game_state->players[game_state->num_players].x = rand() % 100;
    game_state->players[game_state->num_players].y = rand() % 100;
    game_state->num_players++;
}

void remove_player(game_state_t *game_state, char *name) {
    int i;
    for (i = 0; i < game_state->num_players; i++) {
        if (strcmp(game_state->players[i].name, name) == 0) {
            break;
        }
    }
    if (i < game_state->num_players) {
        for (int j = i + 1; j < game_state->num_players; j++) {
            game_state->players[j - 1] = game_state->players[j];
        }
        game_state->num_players--;
    }
}

void move_player(game_state_t *game_state, char *name, int dx, int dy) {
    int i;
    for (i = 0; i < game_state->num_players; i++) {
        if (strcmp(game_state->players[i].name, name) == 0) {
            break;
        }
    }
    if (i < game_state->num_players) {
        game_state->players[i].x += dx;
        game_state->players[i].y += dy;
    }
}

void send_message(game_state_t *game_state, char *name, char *message) {
    // Send message to all other players
    for (int i = 0; i < game_state->num_players; i++) {
        if (strcmp(game_state->players[i].name, name) != 0) {
            printf("%s: %s\n", game_state->players[i].name, message);
        }
    }
}

int main() {
    game_state_t game_state;

    init_game_state(&game_state);

    // Add some players
    add_player(&game_state, "Player 1");
    add_player(&game_state, "Player 2");
    add_player(&game_state, "Player 3");
    add_player(&game_state, "Player 4");

    // Move some players
    move_player(&game_state, "Player 1", 10, 10);
    move_player(&game_state, "Player 2", -10, -10);

    // Send some messages
    send_message(&game_state, "Player 1", "Hello, world!");
    send_message(&game_state, "Player 2", "I'm here!");

    // Remove some players
    remove_player(&game_state, "Player 3");
    remove_player(&game_state, "Player 4");

    return 0;
}