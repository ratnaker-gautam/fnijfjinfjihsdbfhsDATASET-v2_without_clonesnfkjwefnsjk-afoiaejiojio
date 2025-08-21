//GEMINI-pro DATASET v1.0 Category: Game ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_PLAYERS 4
#define MAX_CARDS 52
#define MAX_HAND_SIZE 13

typedef struct {
    int value;
    char suit;
} Card;

typedef struct {
    Card cards[MAX_HAND_SIZE];
    int num_cards;
} Hand;

typedef struct {
    int num_players;
    Hand players[MAX_PLAYERS];
    Card deck[MAX_CARDS];
} Game;

void shuffle_deck(Game *game) {
    int i, j;
    for (i = 0; i < MAX_CARDS; i++) {
        j = rand() % MAX_CARDS;
        Card temp = game->deck[i];
        game->deck[i] = game->deck[j];
        game->deck[j] = temp;
    }
}

void deal_cards(Game *game) {
    int i, j;
    for (i = 0; i < game->num_players; i++) {
        for (j = 0; j < MAX_HAND_SIZE; j++) {
            game->players[i].cards[j] = game->deck[i * MAX_HAND_SIZE + j];
        }
        game->players[i].num_cards = MAX_HAND_SIZE;
    }
}

void print_hand(Hand *hand) {
    int i;
    for (i = 0; i < hand->num_cards; i++) {
        printf("%c%d ", hand->cards[i].suit, hand->cards[i].value);
    }
    printf("\n");
}

int compare_hands(Hand *hand1, Hand *hand2) {
    int i;
    for (i = 0; i < hand1->num_cards; i++) {
        if (hand1->cards[i].value > hand2->cards[i].value) {
            return 1;
        } else if (hand1->cards[i].value < hand2->cards[i].value) {
            return -1;
        }
    }
    return 0;
}

int main() {
    srand(time(NULL));

    Game game;
    game.num_players = 2;

    int i;
    for (i = 0; i < MAX_CARDS; i++) {
        game.deck[i].value = i % 13 + 1;
        game.deck[i].suit = i / 13 + 'C';
    }

    shuffle_deck(&game);
    deal_cards(&game);

    for (i = 0; i < game.num_players; i++) {
        printf("Player %d: ", i + 1);
        print_hand(&game.players[i]);
    }

    int winner = compare_hands(&game.players[0], &game.players[1]);
    if (winner == 1) {
        printf("Player 1 wins!\n");
    } else if (winner == -1) {
        printf("Player 2 wins!\n");
    } else {
        printf("Tie!\n");
    }

    return 0;
}