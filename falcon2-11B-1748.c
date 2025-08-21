//Falcon2-11B DATASET v1.0 Category: Poker Game ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main() {
    char deck[52] = {'A', '2', '3', '4', '5', '6', '7', '8', '9', 'T', 'J', 'Q', 'K', 'A'};
    char hand[2][5];
    int dealer, player;
    int numCards;

    printf("Welcome to the C Poker Game!\n");

    // Shuffle the deck
    for (int i = 0; i < 52; i++) {
        int random = rand() % 52;
        char temp = deck[i];
        deck[i] = deck[random];
        deck[random] = temp;
    }

    // Deal two cards to the dealer
    dealer = 0;
    numCards = 2;
    while (numCards--) {
        hand[dealer][numCards] = deck[numCards];
        dealer++;
    }

    // Deal two cards to the player
    player = 0;
    numCards = 2;
    while (numCards--) {
        hand[player][numCards] = deck[numCards];
        player++;
    }

    // Print the cards
    printf("Dealer's Hand: ");
    for (int i = 0; i < 2; i++) {
        for (int j = 0; j < 5; j++) {
            printf("%c ", hand[i][j]);
        }
        printf("\n");
    }
    printf("\n");

    printf("Player's Hand: ");
    for (int i = 0; i < 2; i++) {
        for (int j = 0; j < 5; j++) {
            printf("%c ", hand[i][j]);
        }
        printf("\n");
    }

    // Check for a straight flush
    for (int i = 0; i < 5; i++) {
        if (hand[0][i] == hand[1][i]) {
            if (hand[0][i] == 'A' && hand[1][i] == 'A') {
                if (hand[0][i - 1] == 'K' && hand[0][i + 1] == 'K') {
                    printf("Straight flush, winner is the dealer!\n");
                } else if (hand[1][i - 1] == 'K' && hand[1][i + 1] == 'K') {
                    printf("Straight flush, winner is the player!\n");
                } else {
                    printf("Straight flush, it's a tie!\n");
                }
            } else if (hand[0][i - 1] == 'A' && hand[0][i + 1] == 'A') {
                if (hand[0][i - 2] == 'K' && hand[0][i + 2] == 'K') {
                    printf("Straight flush, winner is the dealer!\n");
                } else if (hand[1][i - 2] == 'K' && hand[1][i + 2] == 'K') {
                    printf("Straight flush, winner is the player!\n");
                } else {
                    printf("Straight flush, it's a tie!\n");
                }
            }
        }
    }

    // Check for a royal flush
    if (hand[0][0] == 'A' && hand[0][1] == 'K' && hand[0][2] == 'Q' && hand[0][3] == 'J' && hand[0][4] == 'T') {
        printf("Royal flush, winner is the dealer!\n");
    } else if (hand[1][0] == 'A' && hand[1][1] == 'K' && hand[1][2] == 'Q' && hand[1][3] == 'J' && hand[1][4] == 'T') {
        printf("Royal flush, winner is the player!\n");
    } else {
        printf("No royal flush, it's a tie!\n");
    }

    return 0;
}