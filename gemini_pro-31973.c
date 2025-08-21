//GEMINI-pro DATASET v1.0 Category: Table Game ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_PLAYERS 4
#define MAX_CARDS 52
#define MAX_CARD_VALUE 13
#define MAX_CARD_SUIT 4

typedef struct {
    int value;
    int suit;
} Card;

typedef struct {
    Card cards[MAX_CARDS];
    int num_cards;
} Deck;

typedef struct {
    Card cards[MAX_CARDS];
    int num_cards;
} Hand;

typedef struct {
    int player_id;
    Hand hand;
} Player;

typedef struct {
    Player players[MAX_PLAYERS];
    int num_players;
    Deck deck;
} Game;

void create_deck(Deck *deck) {
    int i, j;
    for (i = 0; i < MAX_CARD_VALUE; i++) {
        for (j = 0; j < MAX_CARD_SUIT; j++) {
            deck->cards[i * MAX_CARD_SUIT + j].value = i + 1;
            deck->cards[i * MAX_CARD_SUIT + j].suit = j;
        }
    }
    deck->num_cards = MAX_CARDS;
}

void shuffle_deck(Deck *deck) {
    int i, j, temp;
    for (i = 0; i < deck->num_cards; i++) {
        j = rand() % deck->num_cards;
        temp = deck->cards[i].value;
        deck->cards[i].value = deck->cards[j].value;
        deck->cards[j].value = temp;
        temp = deck->cards[i].suit;
        deck->cards[i].suit = deck->cards[j].suit;
        deck->cards[j].suit = temp;
    }
}

void deal_cards(Game *game) {
    int i, j;
    for (i = 0; i < game->num_players; i++) {
        for (j = 0; j < 5; j++) {
            game->players[i].hand.cards[j] = game->deck.cards[game->deck.num_cards - 1];
            game->deck.num_cards--;
            game->players[i].hand.num_cards++;
        }
    }
}

void print_card(Card card) {
    char *values[] = {"A", "2", "3", "4", "5", "6", "7", "8", "9", "10", "J", "Q", "K"};
    char *suits[] = {"♠", "♥", "♦", "♣"};
    printf("%s%s ", values[card.value - 1], suits[card.suit]);
}

void print_hand(Hand hand) {
    int i;
    for (i = 0; i < hand.num_cards; i++) {
        print_card(hand.cards[i]);
    }
    printf("\n");
}

int main() {
    srand(time(NULL));

    Game game;
    game.num_players = 2;

    create_deck(&game.deck);
    shuffle_deck(&game.deck);
    deal_cards(&game);

    int i;
    for (i = 0; i < game.num_players; i++) {
        printf("Player %d: ", i + 1);
        print_hand(game.players[i].hand);
    }

    return 0;
}