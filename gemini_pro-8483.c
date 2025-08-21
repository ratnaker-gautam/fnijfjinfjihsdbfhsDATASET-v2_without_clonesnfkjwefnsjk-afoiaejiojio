//GEMINI-pro DATASET v1.0 Category: Table Game ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_PLAYERS 4
#define MAX_CARDS_PER_PLAYER 13

typedef struct {
    int value;
    char suit;
} Card;

typedef struct {
    Card cards[MAX_CARDS_PER_PLAYER];
    int num_cards;
} Hand;

typedef struct {
    int num_players;
    Hand players[MAX_PLAYERS];
    Card deck[52];
    int deck_size;
} Game;

void create_deck(Game *game) {
    int i, j, k = 0;
    char suits[] = {'S', 'H', 'D', 'C'};

    for (i = 0; i < 4; i++) {
        for (j = 2; j <= 14; j++) {
            game->deck[k].value = j;
            game->deck[k].suit = suits[i];
            k++;
        }
    }

    game->deck_size = 52;
}

void shuffle_deck(Game *game) {
    int i, j;
    Card temp;

    srand(time(NULL));

    for (i = 0; i < game->deck_size; i++) {
        j = rand() % game->deck_size;

        temp = game->deck[i];
        game->deck[i] = game->deck[j];
        game->deck[j] = temp;
    }
}

void deal_cards(Game *game) {
    int i, j;

    for (i = 0; i < game->num_players; i++) {
        for (j = 0; j < MAX_CARDS_PER_PLAYER; j++) {
            game->players[i].cards[j] = game->deck[game->deck_size - 1];
            game->deck_size--;
        }

        game->players[i].num_cards = MAX_CARDS_PER_PLAYER;
    }
}

void print_hand(Hand *hand) {
    int i;

    for (i = 0; i < hand->num_cards; i++) {
        printf("%d%c ", hand->cards[i].value, hand->cards[i].suit);
    }

    printf("\n");
}

void print_game(Game *game) {
    int i;

    for (i = 0; i < game->num_players; i++) {
        printf("Player %d: ", i + 1);
        print_hand(&game->players[i]);
    }

    printf("\n");
}

int main() {
    Game game;

    game.num_players = 4;
    create_deck(&game);
    shuffle_deck(&game);
    deal_cards(&game);
    print_game(&game);

    return 0;
}