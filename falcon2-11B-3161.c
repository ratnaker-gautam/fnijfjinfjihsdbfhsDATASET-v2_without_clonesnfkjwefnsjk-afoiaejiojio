//Falcon2-11B DATASET v1.0 Category: Poker Game ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main(int argc, char *argv[])
{
    // Initialize random seed
    srand(time(NULL));

    // Create a deck of cards
    int card_suits[4] = {2, 3, 4, 5};
    int card_values[13] = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13};
    int deck[52] = {0};

    // Shuffle the deck
    for (int i = 0; i < 52; i++) {
        int j = rand() % 52;
        int temp = deck[i];
        deck[i] = deck[j];
        deck[j] = temp;
    }

    // Deal 2 cards to each player
    int player1[2], player2[2];
    for (int i = 0; i < 2; i++) {
        player1[i] = deck[i];
        player2[i] = deck[i + 52];
        deck[i] = deck[i + 52] = 0;
    }

    // Print the players' hands
    printf("Player 1's hand: ");
    for (int i = 0; i < 2; i++) {
        printf("%d ", player1[i]);
    }
    printf("\n");

    printf("Player 2's hand: ");
    for (int i = 0; i < 2; i++) {
        printf("%d ", player2[i]);
    }
    printf("\n");

    // Check for pairs and flush
    int pairs[4] = {0};
    int flush = 0;
    for (int i = 0; i < 13; i++) {
        int count = 0;
        for (int j = 0; j < 52; j++) {
            if (deck[j] == i) {
                count++;
            }
        }
        if (count == 5) {
            flush = 1;
        }
        if (count == 2 && pairs[card_values[i] - 1] == 0) {
            pairs[card_values[i] - 1] = 1;
        }
    }

    // Determine the winner
    int player1_score = 0, player2_score = 0;
    if (pairs[1] == 1 && pairs[2] == 1) {
        player1_score += 5;
    }
    if (pairs[1] == 1 || pairs[2] == 1) {
        player1_score += 2;
    }
    if (flush == 1) {
        player1_score += 4;
    }
    if (player1_score > player2_score) {
        printf("Player 1 wins!\n");
    } else if (player1_score < player2_score) {
        printf("Player 2 wins!\n");
    } else {
        printf("It's a tie!\n");
    }

    return 0;
}