//Falcon2-11B DATASET v1.0 Category: Poker Game ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>

struct card {
    int value;
    int suit;
};

struct player {
    int chips;
    struct card hand[5];
};

int main() {
    struct player player1, player2;
    struct card card;

    srand(time(NULL));

    player1.chips = 100;
    player2.chips = 100;

    while (player1.chips > 0 && player2.chips > 0) {
        printf("Player 1's hand:\n");
        for (int i = 0; i < 5; i++) {
            card.value = rand() % 13 + 1;
            card.suit = rand() % 4 + 1;
            player1.hand[i] = card;
            printf("%d of %s\n", card.value, card.suit == 1? "Spades" : card.suit == 2? "Hearts" : card.suit == 3? "Diamonds" : "Clubs");
        }
        printf("Player 2's hand:\n");
        for (int i = 0; i < 5; i++) {
            card.value = rand() % 13 + 1;
            card.suit = rand() % 4 + 1;
            player2.hand[i] = card;
            printf("%d of %s\n", card.value, card.suit == 1? "Spades" : card.suit == 2? "Hearts" : card.suit == 3? "Diamonds" : "Clubs");
        }

        printf("\n");

        int winner = compareHands(&player1, &player2);
        if (winner == 1) {
            player1.chips += player2.chips;
            printf("Player 1 wins! Player 1 has %d chips and Player 2 has %d chips.\n", player1.chips, player2.chips);
        } else if (winner == 2) {
            player2.chips += player1.chips;
            printf("Player 2 wins! Player 2 has %d chips and Player 1 has %d chips.\n", player2.chips, player1.chips);
        } else {
            printf("It's a draw!\n");
        }
    }

    if (player1.chips > 0) {
        printf("Player 1 wins! Player 1 has %d chips.\n", player1.chips);
    } else if (player2.chips > 0) {
        printf("Player 2 wins! Player 2 has %d chips.\n", player2.chips);
    } else {
        printf("It's a draw!\n");
    }

    return 0;
}

int compareHands(struct player *player1, struct player *player2) {
    int max = player1->hand[0].value > player2->hand[0].value? player1->hand[0].value : player2->hand[0].value;
    int min = player1->hand[0].value < player2->hand[0].value? player1->hand[0].value : player2->hand[0].value;

    for (int i = 1; i < 5; i++) {
        if (player1->hand[i].value > max) {
            max = player1->hand[i].value;
        }
        if (player1->hand[i].value < min) {
            min = player1->hand[i].value;
        }
        if (player2->hand[i].value > max) {
            max = player2->hand[i].value;
        }
        if (player2->hand[i].value < min) {
            min = player2->hand[i].value;
        }
    }

    if (max == min) {
        return 0;
    } else if (max > min) {
        return 1;
    } else {
        return 2;
    }
}