//GEMINI-pro DATASET v1.0 Category: Game ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <time.h>

#define NUM_PLAYERS 4
#define NUM_CARDS 52

typedef struct {
    int cards[NUM_CARDS];
    int num_cards;
} player_t;

typedef struct {
    pthread_mutex_t lock;
    pthread_cond_t cond;
    int current_player;
    int winner;
    player_t players[NUM_PLAYERS];
} game_t;

void shuffle_cards(int *cards) {
    for (int i = 0; i < NUM_CARDS; i++) {
        int j = rand() % NUM_CARDS;
        int temp = cards[i];
        cards[i] = cards[j];
        cards[j] = temp;
    }
}

void deal_cards(game_t *game) {
    int cards[NUM_CARDS];
    for (int i = 0; i < NUM_CARDS; i++) {
        cards[i] = i;
    }
    shuffle_cards(cards);

    for (int i = 0; i < NUM_PLAYERS; i++) {
        for (int j = 0; j < NUM_CARDS / NUM_PLAYERS; j++) {
            game->players[i].cards[j] = cards[i * (NUM_CARDS / NUM_PLAYERS) + j];
            game->players[i].num_cards++;
        }
    }
}

void *player_thread(void *arg) {
    game_t *game = (game_t *)arg;

    while (game->winner == -1) {
        pthread_mutex_lock(&game->lock);
        while (game->current_player != pthread_self()) {
            pthread_cond_wait(&game->cond, &game->lock);
        }

        // Play a card
        int card = game->players[game->current_player].cards[0];
        printf("Player %d played %d\n", game->current_player, card);
        game->players[game->current_player].num_cards--;
        for (int i = 0; i < game->players[game->current_player].num_cards; i++) {
            game->players[game->current_player].cards[i] = game->players[game->current_player].cards[i + 1];
        }

        // Check if the player has won
        if (game->players[game->current_player].num_cards == 0) {
            game->winner = game->current_player;
            printf("Player %d wins!\n", game->winner);
        } else {
            // Pass the turn to the next player
            game->current_player = (game->current_player + 1) % NUM_PLAYERS;
            pthread_cond_broadcast(&game->cond);
        }

        pthread_mutex_unlock(&game->lock);
    }

    return NULL;
}

int main() {
    srand(time(NULL));

    game_t game;
    pthread_mutex_init(&game.lock, NULL);
    pthread_cond_init(&game.cond, NULL);
    game.current_player = 0;
    game.winner = -1;
    deal_cards(&game);

    pthread_t threads[NUM_PLAYERS];
    for (int i = 0; i < NUM_PLAYERS; i++) {
        pthread_create(&threads[i], NULL, player_thread, &game);
    }

    for (int i = 0; i < NUM_PLAYERS; i++) {
        pthread_join(threads[i], NULL);
    }

    pthread_mutex_destroy(&game.lock);
    pthread_cond_destroy(&game.cond);

    return 0;
}