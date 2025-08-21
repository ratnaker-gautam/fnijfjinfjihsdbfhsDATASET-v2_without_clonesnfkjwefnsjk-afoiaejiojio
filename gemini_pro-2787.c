//GEMINI-pro DATASET v1.0 Category: Table Game ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PLAYERS 4
#define MAX_CARDS 52

struct card {
    int suit;
    int rank;
};

struct player {
    char name[20];
    struct card hand[MAX_CARDS];
    int num_cards;
};

struct game {
    struct player players[MAX_PLAYERS];
    struct card deck[MAX_CARDS];
    int num_players;
    int num_cards_in_deck;
};

void shuffle_deck(struct game *game) {
    int i, j;
    struct card temp;

    for (i = 0; i < game->num_cards_in_deck; i++) {
        j = rand() % game->num_cards_in_deck;
        temp = game->deck[i];
        game->deck[i] = game->deck[j];
        game->deck[j] = temp;
    }
}

void deal_cards(struct game *game) {
    int i, j;

    for (i = 0; i < game->num_players; i++) {
        for (j = 0; j < 5; j++) {
            game->players[i].hand[j] = game->deck[game->num_cards_in_deck - 1 - j];
            game->num_cards_in_deck--;
        }
    }
}

void print_hand(struct player *player) {
    int i;

    for (i = 0; i < player->num_cards; i++) {
        printf("%s of %s\n",
            player->hand[i].rank == 0 ? "Ace" :
            player->hand[i].rank == 10 ? "Jack" :
            player->hand[i].rank == 11 ? "Queen" :
            player->hand[i].rank == 12 ? "King" :
            player->hand[i].rank == 13 ? "Ace" :
            player->hand[i].rank == 14 ? "Ace" : "",
            player->hand[i].suit == 0 ? "Hearts" :
            player->hand[i].suit == 1 ? "Diamonds" :
            player->hand[i].suit == 2 ? "Clubs" :
            player->hand[i].suit == 3 ? "Spades" : "");
    }
}

int main() {
    struct game game;
    int i;

    srand(time(NULL));

    game.num_players = 2;
    game.num_cards_in_deck = 52;

    for (i = 0; i < MAX_CARDS; i++) {
        game.deck[i].suit = i / 13;
        game.deck[i].rank = i % 13;
    }

    shuffle_deck(&game);
    deal_cards(&game);

    for (i = 0; i < game.num_players; i++) {
        printf("Player %d's hand:\n", i + 1);
        print_hand(&game.players[i]);
        printf("\n");
    }

    return 0;
}