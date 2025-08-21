//Falcon-180B DATASET v1.0 Category: Terminal Based Game ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define HEARTS "\u2665"
#define DIAMONDS "\u2666"
#define SPADES "\u2660"
#define CLUBS "\u2663"

void print_card(char suit, int value) {
    switch (suit) {
        case 'H':
            printf("%c%c", HEARTS, value + 'A');
            break;
        case 'D':
            printf("%c%c", DIAMONDS, value + 'A');
            break;
        case 'S':
            printf("%c%c", SPADES, value + 'A');
            break;
        case 'C':
            printf("%c%c", CLUBS, value + 'A');
            break;
    }
}

int main() {
    srand(time(NULL));

    int player_score = 0;
    int dealer_score = 0;
    char player_hand[7];
    char dealer_hand[7];

    for (int i = 0; i < 7; i++) {
        char suit = 'H' + (rand() % 3);
        int value = rand() % 13 + 1;

        if (i < 5) {
            player_hand[i] = suit;
            player_score += value;
        } else {
            dealer_hand[i - 5] = suit;
            dealer_score += value;
        }
    }

    printf("\nPlayer's hand:\n");
    for (int i = 0; i < 5; i++) {
        print_card(player_hand[i], i + 1);
        printf(" ");
    }

    printf("\nDealer's hand:\n");
    for (int i = 0; i < 5; i++) {
        print_card(dealer_hand[i], i + 1);
        printf(" ");
    }

    if (player_score > 21 || dealer_score > 21) {
        printf("\nBust! Game over.\n");
    } else if (player_score == 21 && dealer_score < 21) {
        printf("\nBlackjack! You win!\n");
    } else if (dealer_score == 21 && player_score < 21) {
        printf("\nDealer wins.\n");
    } else if (player_score > dealer_score) {
        printf("\nYou win!\n");
    } else if (player_score < dealer_score) {
        printf("\nDealer wins.\n");
    } else {
        printf("\nIt's a tie.\n");
    }

    return 0;
}