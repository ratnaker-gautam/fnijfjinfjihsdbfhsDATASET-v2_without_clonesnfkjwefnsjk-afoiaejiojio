//Falcon2-11B DATASET v1.0 Category: Poker Game ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct card {
    int rank;
    char suit;
} card;

typedef struct hand {
    card *cards;
    int num_cards;
} hand;

void deal_hand(hand *h, int num_cards) {
    h->num_cards = num_cards;
    h->cards = (card *)malloc(num_cards * sizeof(card));

    srand(time(NULL));
    for (int i = 0; i < num_cards; i++) {
        int rank = rand() % 13 + 1;
        char suit = (char)('A' + rand() % 4);
        h->cards[i].rank = rank;
        h->cards[i].suit = suit;
    }
}

int compare_hands(const void *a, const void *b) {
    hand *hand_a = (hand *)a;
    hand *hand_b = (hand *)b;

    int num_aces_a = 0;
    int num_aces_b = 0;
    for (int i = 0; i < hand_a->num_cards; i++) {
        if (hand_a->cards[i].rank == 1) {
            num_aces_a++;
        }
    }
    for (int i = 0; i < hand_b->num_cards; i++) {
        if (hand_b->cards[i].rank == 1) {
            num_aces_b++;
        }
    }

    if (num_aces_a > num_aces_b) {
        return -1;
    }
    else if (num_aces_a < num_aces_b) {
        return 1;
    }
    else {
        int num_pairs_a = 0;
        int num_pairs_b = 0;
        for (int i = 0; i < hand_a->num_cards; i++) {
            for (int j = i + 1; j < hand_a->num_cards; j++) {
                if (hand_a->cards[i].rank == hand_a->cards[j].rank) {
                    num_pairs_a++;
                }
            }
        }
        for (int i = 0; i < hand_b->num_cards; i++) {
            for (int j = i + 1; j < hand_b->num_cards; j++) {
                if (hand_b->cards[i].rank == hand_b->cards[j].rank) {
                    num_pairs_b++;
                }
            }
        }

        if (num_pairs_a > num_pairs_b) {
            return -1;
        }
        else if (num_pairs_a < num_pairs_b) {
            return 1;
        }
        else {
            int num_high_cards_a = 0;
            int num_high_cards_b = 0;
            for (int i = 0; i < hand_a->num_cards; i++) {
                if (hand_a->cards[i].rank == 1) {
                    num_high_cards_a++;
                }
            }
            for (int i = 0; i < hand_b->num_cards; i++) {
                if (hand_b->cards[i].rank == 1) {
                    num_high_cards_b++;
                }
            }

            if (num_high_cards_a > num_high_cards_b) {
                return -1;
            }
            else if (num_high_cards_a < num_high_cards_b) {
                return 1;
            }
            else {
                return 0;
            }
        }
    }
}

int main() {
    srand(time(NULL));

    int num_players = 2;
    hand *hands[num_players];
    for (int i = 0; i < num_players; i++) {
        deal_hand(hands[i], 5);
    }

    for (int i = 0; i < num_players; i++) {
        printf("Player %d's hand: ", i + 1);
        for (int j = 0; j < hands[i]->num_cards; j++) {
            printf("%c %d\n", hands[i]->cards[j].suit, hands[i]->cards[j].rank);
        }
    }

    for (int i = 0; i < num_players; i++) {
        for (int j = i + 1; j < num_players; j++) {
            if (compare_hands(hands[i], hands[j]) == 1) {
                printf("%d beats %d\n", i + 1, j + 1);
            }
            else if (compare_hands(hands[i], hands[j]) == -1) {
                printf("%d is beaten by %d\n", i + 1, j + 1);
            }
            else {
                printf("%d and %d tie\n", i + 1, j + 1);
            }
        }
    }

    return 0;
}