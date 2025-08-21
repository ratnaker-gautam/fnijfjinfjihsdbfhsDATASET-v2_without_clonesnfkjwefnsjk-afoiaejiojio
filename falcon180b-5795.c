//Falcon-180B DATASET v1.0 Category: Poker Game ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define DECK_SIZE 52
#define NUM_PLAYERS 2
#define NUM_CARDS_DEALT 5

enum CardSuit { HEARTS, DIAMONDS, CLUBS, SPADES };
enum CardRank { TWO, THREE, FOUR, FIVE, SIX, SEVEN, EIGHT, NINE, TEN, JACK, QUEEN, KING, ACE };

struct Card {
    enum CardSuit suit;
    enum CardRank rank;
};

void print_card(struct Card card) {
    printf("%c%c ", card.rank, card.suit);
}

void print_hand(struct Card hand[], int num_cards) {
    for (int i = 0; i < num_cards; i++) {
        print_card(hand[i]);
        printf(" ");
    }
    printf("\n");
}

int compare_cards(const void *a, const void *b) {
    struct Card card_a = *((struct Card *)a);
    struct Card card_b = *((struct Card *)b);

    if (card_a.rank > card_b.rank) {
        return 1;
    } else if (card_a.rank < card_b.rank) {
        return -1;
    } else {
        return 0;
    }
}

int main() {
    srand(time(NULL));

    struct Card deck[DECK_SIZE];
    for (int i = 0; i < DECK_SIZE; i++) {
        deck[i].suit = (enum CardSuit)rand() % 4;
        deck[i].rank = (enum CardRank)rand() % 13;
    }

    struct Card player_hands[NUM_PLAYERS][NUM_CARDS_DEALT];
    for (int i = 0; i < NUM_PLAYERS; i++) {
        for (int j = 0; j < NUM_CARDS_DEALT; j++) {
            int card_index = rand() % DECK_SIZE;
            player_hands[i][j] = deck[card_index];
            deck[card_index] = deck[DECK_SIZE - 1];
            deck[DECK_SIZE - 1] = player_hands[i][j];
        }
    }

    for (int i = 0; i < NUM_PLAYERS; i++) {
        qsort(player_hands[i], NUM_CARDS_DEALT, sizeof(struct Card), compare_cards);
    }

    printf("Player 1's hand:\n");
    print_hand(player_hands[0], NUM_CARDS_DEALT);

    printf("Player 2's hand:\n");
    print_hand(player_hands[1], NUM_CARDS_DEALT);

    return 0;
}