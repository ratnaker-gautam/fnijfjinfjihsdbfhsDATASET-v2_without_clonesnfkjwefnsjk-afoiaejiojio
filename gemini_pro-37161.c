//GEMINI-pro DATASET v1.0 Category: Game ; Style: protected
#include <stdio.h>
#include <stdlib.h>

#define MAX_PLAYERS 4
#define MAX_CARDS 13

typedef struct {
    int value;
    char suit;
} Card;

typedef struct {
    Card cards[MAX_CARDS];
    int num_cards;
} Hand;

typedef struct {
    Hand hands[MAX_PLAYERS];
    int num_players;
} Game;

void print_card(Card card) {
    char *suits[] = {"S", "H", "D", "C"};
    char *values[] = {"A", "2", "3", "4", "5", "6", "7", "8", "9", "10", "J", "Q", "K"};
    printf("%s%s ", values[card.value], suits[card.suit]);
}

void print_hand(Hand hand) {
    for (int i = 0; i < hand.num_cards; i++) {
        print_card(hand.cards[i]);
    }
    printf("\n");
}

void print_game(Game game) {
    for (int i = 0; i < game.num_players; i++) {
        printf("Player %d: ", i + 1);
        print_hand(game.hands[i]);
    }
}

void shuffle_deck(Card deck[]) {
    for (int i = 0; i < MAX_CARDS * MAX_PLAYERS; i++) {
        int j = rand() % (MAX_CARDS * MAX_PLAYERS);
        Card temp = deck[i];
        deck[i] = deck[j];
        deck[j] = temp;
    }
}

void deal_cards(Game *game, Card deck[]) {
    int card_index = 0;
    for (int i = 0; i < game->num_players; i++) {
        for (int j = 0; j < MAX_CARDS; j++) {
            game->hands[i].cards[j] = deck[card_index];
            card_index++;
        }
        game->hands[i].num_cards = MAX_CARDS;
    }
}

int main() {
    srand(time(NULL));

    Card deck[MAX_CARDS * MAX_PLAYERS];
    for (int i = 0; i < MAX_PLAYERS; i++) {
        for (int j = 0; j < MAX_CARDS; j++) {
            deck[i * MAX_CARDS + j].value = j;
            deck[i * MAX_CARDS + j].suit = i;
        }
    }

    shuffle_deck(deck);

    Game game;
    game.num_players = 2;
    deal_cards(&game, deck);

    print_game(game);

    return 0;
}