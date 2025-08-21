//Falcon-180B DATASET v1.0 Category: Poker Game ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define DECK_SIZE 52
#define NUM_PLAYERS 2
#define NUM_CARDS_DEALT 5

struct card {
    int suit;
    int rank;
};

void shuffle(struct card deck[]) {
    int i, j;
    for (i = 0; i < DECK_SIZE; i++) {
        j = rand() % DECK_SIZE;
        struct card temp = deck[i];
        deck[i] = deck[j];
        deck[j] = temp;
    }
}

void deal_card(struct card deck[], struct card hand[]) {
    int i = 0;
    while (i < NUM_CARDS_DEALT) {
        hand[i] = deck[i];
        i++;
    }
}

void print_hand(struct card hand[]) {
    int i;
    for (i = 0; i < NUM_CARDS_DEALT; i++) {
        printf("%d of %d\n", hand[i].rank, hand[i].suit);
    }
}

int evaluate_hand(struct card hand[]) {
    int i;
    int score = 0;
    for (i = 0; i < NUM_CARDS_DEALT; i++) {
        switch (hand[i].rank) {
            case 2:
                score += 2;
                break;
            case 3:
            case 4:
            case 5:
            case 6:
                score += 3;
                break;
            case 7:
            case 8:
            case 9:
                score += 4;
                break;
            case 10:
            case 11:
            case 12:
            case 13:
                score += 5;
                break;
            case 14:
                score += 6;
                break;
            default:
                score += 0;
        }
    }
    return score;
}

int main() {
    struct card deck[DECK_SIZE];
    int i, j;
    for (i = 0; i < DECK_SIZE; i++) {
        deck[i].rank = i + 1;
        deck[i].suit = rand() % 4;
    }
    shuffle(deck);

    struct card hand1[NUM_CARDS_DEALT];
    struct card hand2[NUM_CARDS_DEALT];
    int player_score[NUM_PLAYERS] = {0, 0};

    deal_card(deck, hand1);
    deal_card(deck, hand2);

    print_hand(hand1);
    printf("Player 1 score: %d\n", evaluate_hand(hand1));

    print_hand(hand2);
    printf("Player 2 score: %d\n", evaluate_hand(hand2));

    return 0;
}