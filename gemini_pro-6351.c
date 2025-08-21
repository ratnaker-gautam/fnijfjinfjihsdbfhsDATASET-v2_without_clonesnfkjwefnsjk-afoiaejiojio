//GEMINI-pro DATASET v1.0 Category: Table Game ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PLAYERS 4
#define MAX_CARDS 52

typedef struct {
    int value;
    char suit;
} Card;

typedef struct {
    Card hand[MAX_CARDS];
    int num_cards;
} Player;

typedef struct {
    Player players[MAX_PLAYERS];
    int num_players;
} Game;

void print_card(Card card) {
    char *suits[] = {"Hearts", "Diamonds", "Clubs", "Spades"};
    char *values[] = {"Two", "Three", "Four", "Five", "Six", "Seven", "Eight", "Nine", "Ten", "Jack", "Queen", "King", "Ace"};
    printf("%s of %s\n", values[card.value - 2], suits[card.suit - 'H']);
}

void print_hand(Player player) {
    for (int i = 0; i < player.num_cards; i++) {
        print_card(player.hand[i]);
    }
}

void shuffle_deck(Card deck[]) {
    for (int i = 0; i < MAX_CARDS; i++) {
        int r = rand() % MAX_CARDS;
        Card temp = deck[i];
        deck[i] = deck[r];
        deck[r] = temp;
    }
}

void deal_cards(Game *game, Card deck[]) {
    for (int i = 0; i < game->num_players; i++) {
        for (int j = 0; j < 5; j++) {
            game->players[i].hand[j] = deck[i * 5 + j];
            game->players[i].num_cards++;
        }
    }
}

int main() {
    srand(time(NULL));

    Game game;
    game.num_players = 2;

    Card deck[MAX_CARDS];
    for (int i = 0; i < MAX_CARDS; i++) {
        deck[i].value = (i % 13) + 2;
        deck[i].suit = 'H' + (i / 13);
    }

    shuffle_deck(deck);
    deal_cards(&game, deck);

    for (int i = 0; i < game.num_players; i++) {
        printf("Player %d's hand:\n", i + 1);
        print_hand(game.players[i]);
    }

    return 0;
}