//GEMINI-pro DATASET v1.0 Category: Poker Game ; Style: funny
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

typedef struct {
    char suit;
    int rank;
} Card;

typedef struct {
    Card cards[5];
    int hand_rank;
} Hand;

int compare_cards(const void *a, const void *b) {
    Card *card1 = (Card *)a;
    Card *card2 = (Card *)b;
    return card1->rank - card2->rank;
}

int evaluate_hand(Hand *hand) {
    qsort(hand->cards, 5, sizeof(Card), compare_cards);

    if (hand->cards[0].rank == hand->cards[4].rank) {
        return 9; // royal flush
    } else if (hand->cards[0].suit == hand->cards[4].suit) {
        return 8; // straight flush
    } else if (hand->cards[0].rank == hand->cards[1].rank && hand->cards[0].rank == hand->cards[2].rank && hand->cards[0].rank == hand->cards[3].rank) {
        return 7; // four of a kind
    } else if (hand->cards[0].rank == hand->cards[1].rank && hand->cards[0].rank == hand->cards[2].rank) {
        return 6; // full house
    } else if (hand->cards[0].rank == hand->cards[1].rank || hand->cards[1].rank == hand->cards[2].rank || hand->cards[2].rank == hand->cards[3].rank || hand->cards[3].rank == hand->cards[4].rank) {
        return 5; // three of a kind
    } else if (hand->cards[0].suit == hand->cards[1].suit && hand->cards[1].suit == hand->cards[2].suit || hand->cards[2].suit == hand->cards[3].suit && hand->cards[3].suit == hand->cards[4].suit || hand->cards[1].suit == hand->cards[2].suit && hand->cards[2].suit == hand->cards[3].suit) {
        return 4; // flush
    } else if (hand->cards[0].rank + 1 == hand->cards[1].rank && hand->cards[1].rank + 1 == hand->cards[2].rank && hand->cards[2].rank + 1 == hand->cards[3].rank) {
        return 3; // straight
    } else if (hand->cards[0].rank == hand->cards[1].rank || hand->cards[1].rank == hand->cards[2].rank || hand->cards[2].rank == hand->cards[3].rank) {
        return 2; // two pair
    } else if (hand->cards[0].rank == hand->cards[1].rank) {
        return 1; // one pair
    } else {
        return 0; // high card
    }
}

void print_hand(Hand *hand) {
    for (int i = 0; i < 5; i++) {
        printf("%c%d ", hand->cards[i].suit, hand->cards[i].rank);
    }
    printf("\n");
}

int main() {
    srand(time(NULL));

    // create the deck of cards
    Card deck[52];
    for (int i = 0; i < 52; i++) {
        deck[i].suit = "CDHS"[i / 13];
        deck[i].rank = i % 13 + 1;
    }

    // shuffle the deck
    for (int i = 0; i < 52; i++) {
        int j = rand() % 52;
        Card temp = deck[i];
        deck[i] = deck[j];
        deck[j] = temp;
    }

    // deal the hands
    Hand hands[5];
    for (int i = 0; i < 5; i++) {
        for (int j = 0; j < 5; j++) {
            hands[i].cards[j] = deck[i * 5 + j];
        }
    }

    // evaluate the hands
    for (int i = 0; i < 5; i++) {
        hands[i].hand_rank = evaluate_hand(&hands[i]);
    }

    // find the winning hand
    int winning_hand = 0;
    for (int i = 1; i < 5; i++) {
        if (hands[i].hand_rank > hands[winning_hand].hand_rank) {
            winning_hand = i;
        }
    }

    // print the winning hand
    printf("The winning hand is: ");
    print_hand(&hands[winning_hand]);

    return 0;
}