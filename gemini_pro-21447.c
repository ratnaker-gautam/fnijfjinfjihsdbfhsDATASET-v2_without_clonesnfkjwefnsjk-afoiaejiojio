//GEMINI-pro DATASET v1.0 Category: Smart home automation ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <pthread.h>

#define MAX_PLAYERS 4

typedef struct {
    int id;
    char name[32];
    int score;
} player_t;

typedef struct {
    int num_players;
    player_t players[MAX_PLAYERS];
} game_t;

game_t game;

pthread_mutex_t lock;

void init_game() {
    game.num_players = 0;
    for (int i = 0; i < MAX_PLAYERS; i++) {
        game.players[i].id = -1;
        strcpy(game.players[i].name, "");
        game.players[i].score = 0;
    }
}

int add_player(char *name) {
    pthread_mutex_lock(&lock);
    if (game.num_players >= MAX_PLAYERS) {
        pthread_mutex_unlock(&lock);
        return -1;
    }

    int id = game.num_players++;
    strcpy(game.players[id].name, name);
    game.players[id].score = 0;
    
    pthread_mutex_unlock(&lock);
    return id;
}

int remove_player(int id) {
    pthread_mutex_lock(&lock);
    if (id < 0 || id >= game.num_players) {
        pthread_mutex_unlock(&lock);
        return -1;
    }

    for (int i = id + 1; i < game.num_players; i++) {
        game.players[i - 1] = game.players[i];
    }
    game.num_players--;
    
    pthread_mutex_unlock(&lock);
    return 0;
}

int get_player_score(int id) {
    pthread_mutex_lock(&lock);
    if (id < 0 || id >= game.num_players) {
        pthread_mutex_unlock(&lock);
        return -1;
    }

    int score = game.players[id].score;
    pthread_mutex_unlock(&lock);
    return score;
}

int set_player_score(int id, int score) {
    pthread_mutex_lock(&lock);
    if (id < 0 || id >= game.num_players) {
        pthread_mutex_unlock(&lock);
        return -1;
    }

    game.players[id].score = score;
    
    pthread_mutex_unlock(&lock);
    return 0;
}

void print_game_state() {
    printf("Game state:\n");
    for (int i = 0; i < game.num_players; i++) {
        printf("Player %d: %s, score: %d\n", game.players[i].id, game.players[i].name, game.players[i].score);
    }
}

int main() {
    init_game();
    pthread_mutex_init(&lock, NULL);

    // Add some players
    int player1_id = add_player("Player 1");
    int player2_id = add_player("Player 2");

    // Set their scores
    set_player_score(player1_id, 100);
    set_player_score(player2_id, 200);

    // Print the game state
    print_game_state();

    // Remove a player
    remove_player(player1_id);

    // Print the game state again
    print_game_state();

    return 0;
}