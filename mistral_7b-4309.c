//MISTRAL-7B DATASET v1.0 Category: Poker Game ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct Card {
    int suit;
    int value;
} Card;

void print_card(Card card) {
    switch (card.suit) {
        case 0:
            printf("Clubs");
            break;
        case 1:
            printf("Diamonds");
            break;
        case 2:
            printf("Hearts");
            break;
        case 3:
            printf("Spades");
            break;
    }

    switch (card.value) {
        case 1:
            printf(" Ace");
            break;
        case 11:
            printf(" Jack");
            break;
        case 12:
            printf(" Queen");
            break;
        case 13:
            printf(" King");
            break;
        default:
            printf("%d", card.value);
            break;
    }
}

Card deal_card() {
    Card card;
    card.value = rand() % 13 + 1;
    card.suit = rand() % 4;
    return card;
}

void print_hand(Card hand1[5], Card hand2[5]) {
    printf("Player 1: ");
    for (int i = 0; i < 5; i++) {
        print_card(hand1[i]);
        printf(" ");
    }
    printf("\nPlayer 2: ");
    for (int i = 0; i < 5; i++) {
        print_card(hand2[i]);
        printf(" ");
    }
    printf("\n");
}

int main() {
    srand(time(NULL));

    Card player1[5];
    Card player2[5];

    for (int i = 0; i < 5; i++) {
        player1[i] = deal_card();
        player2[i] = deal_card();
    }

    print_hand(player1, player2);

    int player1_score = 0, player2_score = 0;

    for (int i = 0; i < 5; i++) {
        if (player1[i].value >= 10) {
            player1_score += 10;
        } else {
            player1_score += player1[i].value;
        }

        if (player2[i].value >= 10) {
            player2_score += 10;
        } else {
            player2_score += player2[i].value;
        }
    }

    if (player1_score > player2_score) {
        printf("Player 1 wins!\n");
    } else if (player1_score < player2_score) {
        printf("Player 2 wins!\n");
    } else {
        printf("It's a tie!\n");
    }

    printf("Player 1 score: %d\n", player1_score);
    printf("Player 2 score: %d\n", player2_score);

    return 0;
}