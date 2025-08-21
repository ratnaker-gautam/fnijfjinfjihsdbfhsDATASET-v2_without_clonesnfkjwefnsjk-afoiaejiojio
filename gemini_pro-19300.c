//GEMINI-pro DATASET v1.0 Category: Table Game ; Style: paranoid
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdbool.h>
#include <pthread.h>

#define MAX_PLAYERS 10
#define MAX_CARDS 52

struct thread_data {
    int player_id;
    int opponent_id;
    int credits;
    bool is_bust;
};

struct player {
    int id;
    char name[20];
    int credits;
    bool is_bust;
};

struct game {
    struct player players[MAX_PLAYERS];
    int current_player;
    int num_players;
    int deck[MAX_CARDS];
    int deck_size;
};

struct game game;

pthread_mutex_t game_lock;

void *player_thread(void *args) {
    struct thread_data *data = (struct thread_data *)args;

    while (true) {
        pthread_mutex_lock(&game_lock);

        if (data->is_bust || game.players[data->opponent_id].is_bust) {
            pthread_mutex_unlock(&game_lock);
            break;
        }

        printf("Player %s's turn\n", game.players[data->player_id].name);

        int choice = 0;
        while (choice != 1 && choice != 2) {
            printf("1. Hit\n2. Stand\n");
            scanf("%d", &choice);
        }

        if (choice == 1) {
            int card = game.deck[game.deck_size - 1];
            game.deck_size--;

            game.players[data->player_id].credits += card;

            if (game.players[data->player_id].credits > 21) {
                game.players[data->player_id].is_bust = true;
            }
        } else {
            pthread_mutex_unlock(&game_lock);
            break;
        }

        pthread_mutex_unlock(&game_lock);
    }

    return NULL;
}

int main() {
    pthread_t threads[MAX_PLAYERS];
    struct thread_data thread_data[MAX_PLAYERS];

    pthread_mutex_init(&game_lock, NULL);

    game.num_players = 0;
    game.deck_size = MAX_CARDS;

    for (int i = 0; i < MAX_CARDS; i++) {
        game.deck[i] = i % 13 + 1;
    }

    printf("Welcome to the game of table!\n");

    while (game.num_players < 2 || game.num_players > MAX_PLAYERS) {
        printf("Enter the number of players (2-%d): ", MAX_PLAYERS);
        scanf("%d", &game.num_players);
    }

    for (int i = 0; i < game.num_players; i++) {
        printf("Enter the name of player %d: ", i + 1);
        scanf("%s", game.players[i].name);
        game.players[i].id = i;
        game.players[i].credits = 0;
        game.players[i].is_bust = false;
    }

    for (int i = 0; i < game.num_players - 1; i++) {
        for (int j = i + 1; j < game.num_players; j++) {
            thread_data[i].player_id = i;
            thread_data[i].opponent_id = j;
            thread_data[i].credits = game.players[i].credits;
            thread_data[i].is_bust = game.players[i].is_bust;
            pthread_create(&threads[i], NULL, player_thread, &thread_data[i]);
        }
    }

    for (int i = 0; i < game.num_players - 1; i++) {
        pthread_join(threads[i], NULL);
    }

    pthread_mutex_destroy(&game_lock);

    int winning_player = -1;
    int max_credits = -1;

    for (int i = 0; i < game.num_players; i++) {
        if (!game.players[i].is_bust && (game.players[i].credits > max_credits || winning_player == -1)) {
            winning_player = i;
            max_credits = game.players[i].credits;
        }
    }

    if (winning_player == -1) {
        printf("All players busted!\n");
    } else {
        printf("Player %s wins with %d credits!\n", game.players[winning_player].name, game.players[winning_player].credits);
    }

    return 0;
}