//GEMINI-pro DATASET v1.0 Category: Table Game ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define NUM_PLAYERS 4
#define NUM_CARDS 52

typedef struct player {
    char name[20];
    int score;
    int hand[NUM_CARDS];
} player_t;

typedef struct game {
    player_t players[NUM_PLAYERS];
    int deck[NUM_CARDS];
    int current_player;
    int current_card;
} game_t;

void init_game(game_t *game) {
    int i, j;

    // Initialize the players.
    for (i = 0; i < NUM_PLAYERS; i++) {
        sprintf(game->players[i].name, "Player %d", i + 1);
        game->players[i].score = 0;
        for (j = 0; j < NUM_CARDS; j++) {
            game->players[i].hand[j] = -1;
        }
    }

    // Initialize the deck.
    for (i = 0; i < NUM_CARDS; i++) {
        game->deck[i] = i;
    }

    // Shuffle the deck.
    srand(time(NULL));
    for (i = 0; i < NUM_CARDS; i++) {
        int j = rand() % NUM_CARDS;
        int tmp = game->deck[i];
        game->deck[i] = game->deck[j];
        game->deck[j] = tmp;
    }

    // Deal the cards.
    for (i = 0; i < NUM_CARDS; i++) {
        for (j = 0; j < NUM_PLAYERS; j++) {
            game->players[j].hand[i] = game->deck[i];
        }
    }

    // Set the current player and card.
    game->current_player = 0;
    game->current_card = 0;
}

void print_game(game_t *game) {
    int i, j;

    // Print the players.
    for (i = 0; i < NUM_PLAYERS; i++) {
        printf("%s: %d\n", game->players[i].name, game->players[i].score);
    }

    // Print the deck.
    printf("Deck:\n");
    for (i = 0; i < NUM_CARDS; i++) {
        printf("%d ", game->deck[i]);
    }
    printf("\n");

    // Print the current player and card.
    printf("Current player: %s\n", game->players[game->current_player].name);
    printf("Current card: %d\n", game->deck[game->current_card]);
}

int main() {
    game_t game;

    // Initialize the game.
    init_game(&game);

    // Print the game.
    print_game(&game);

    return 0;
}