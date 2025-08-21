//GEMINI-pro DATASET v1.0 Category: Poker Game ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_CARDS 52
#define NUM_PLAYERS 4

typedef struct {
    int rank;
    int suit;
} Card;

typedef struct {
    Card cards[5];
} Hand;

void print_card(Card card) {
    char *ranks[] = {"2", "3", "4", "5", "6", "7", "8", "9", "10", "J", "Q", "K", "A"};
    char *suits[] = {"Hearts", "Diamonds", "Clubs", "Spades"};
    printf("%s of %s\n", ranks[card.rank], suits[card.suit]);
}

void print_hand(Hand hand) {
    for (int i = 0; i < 5; i++) {
        print_card(hand.cards[i]);
    }
}

int compare_cards(Card card1, Card card2) {
    if (card1.rank > card2.rank) {
        return 1;
    } else if (card1.rank < card2.rank) {
        return -1;
    } else {
        return 0;
    }
}

int compare_hands(Hand hand1, Hand hand2) {
    for (int i = 0; i < 5; i++) {
        int comparison = compare_cards(hand1.cards[i], hand2.cards[i]);
        if (comparison != 0) {
            return comparison;
        }
    }
    return 0;
}

void shuffle_deck(Card deck[]) {
    for (int i = 0; i < NUM_CARDS; i++) {
        int j = rand() % NUM_CARDS;
        Card temp = deck[i];
        deck[i] = deck[j];
        deck[j] = temp;
    }
}

void deal_cards(Card deck[], Hand hands[]) {
    for (int i = 0; i < NUM_PLAYERS; i++) {
        for (int j = 0; j < 5; j++) {
            hands[i].cards[j] = deck[i * 5 + j];
        }
    }
}

int main() {
    srand(time(NULL));

    Card deck[NUM_CARDS];
    for (int i = 0; i < NUM_CARDS; i++) {
        deck[i].rank = i % 13;
        deck[i].suit = i / 13;
    }

    shuffle_deck(deck);

    Hand hands[NUM_PLAYERS];
    deal_cards(deck, hands);

    for (int i = 0; i < NUM_PLAYERS; i++) {
        printf("Player %d's hand:\n", i + 1);
        print_hand(hands[i]);
        printf("\n");
    }

    int winning_player = -1;
    Hand winning_hand;
    for (int i = 0; i < NUM_PLAYERS; i++) {
        if (winning_player == -1 || compare_hands(hands[i], winning_hand) > 0) {
            winning_player = i;
            winning_hand = hands[i];
        }
    }

    printf("Player %d wins with the following hand:\n", winning_player + 1);
    print_hand(winning_hand);

    return 0;
}