//GEMINI-pro DATASET v1.0 Category: Table Game ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PLAYERS 4
#define MAX_CARDS 52

typedef struct {
    int rank;
    int suit;
} card_t;

typedef struct {
    int num_players;
    int current_player;
    card_t deck[MAX_CARDS];
    card_t hands[MAX_PLAYERS][MAX_CARDS];
} game_t;

void init_deck(game_t *game) {
    int i, j;
    for (i = 0; i < MAX_CARDS; i++) {
        game->deck[i].rank = i % 13 + 1;
        game->deck[i].suit = i / 13;
    }
}

void shuffle_deck(game_t *game) {
    int i, j;
    for (i = 0; i < MAX_CARDS; i++) {
        j = rand() % MAX_CARDS;
        card_t tmp = game->deck[i];
        game->deck[i] = game->deck[j];
        game->deck[j] = tmp;
    }
}

void deal_cards(game_t *game) {
    int i, j;
    for (i = 0; i < MAX_PLAYERS; i++) {
        for (j = 0; j < MAX_CARDS; j++) {
            game->hands[i][j] = game->deck[i * MAX_CARDS + j];
        }
    }
}

void print_card(card_t card) {
    char *ranks[] = {"2", "3", "4", "5", "6", "7", "8", "9", "10", "J", "Q", "K", "A"};
    char *suits[] = {"♠", "♥", "♦", "♣"};
    printf("%s%s", ranks[card.rank - 1], suits[card.suit]);
}

void print_hand(card_t hand[], int num_cards) {
    int i;
    for (i = 0; i < num_cards; i++) {
        print_card(hand[i]);
        printf(" ");
    }
    printf("\n");
}

void print_game(game_t *game) {
    int i;
    for (i = 0; i < game->num_players; i++) {
        printf("Player %d: ", i + 1);
        print_hand(game->hands[i], MAX_CARDS);
    }
    printf("\n");
}

int main() {
    game_t game;
    game.num_players = 4;
    game.current_player = 0;
    init_deck(&game);
    shuffle_deck(&game);
    deal_cards(&game);
    print_game(&game);
    return 0;
}