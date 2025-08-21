//Falcon2-11B DATASET v1.0 Category: Table Game ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Function to shuffle a deck of cards
void shuffle(int* deck, int size) {
    int i, j;
    for (i = size - 1; i > 0; i--) {
        j = rand() % (i + 1);
        int temp = deck[i];
        deck[i] = deck[j];
        deck[j] = temp;
    }
}

// Function to deal a card to a player
void deal(int* deck, int* player1, int* player2, int size) {
    int i;
    for (i = 0; i < size; i++) {
        (*player1) = (*player1) + 1;
        (*player2) = (*player2) + 1;
        printf("%d: %d\n", *player1, *player2);
    }
}

// Function to compare two cards and determine the winner
int compare(int card1, int card2) {
    if (card1 > card2) {
        return 1;
    } else if (card1 < card2) {
        return -1;
    } else {
        return 0;
    }
}

// Function to play a round of war
void playWar(int* deck, int size) {
    int player1, player2;
    int card1, card2;
    int winner;
    int i;

    printf("Dealing cards...\n");
    shuffle(deck, size);

    deal(deck, &player1, &player2, size);

    while (player1!= 0 && player2!= 0) {
        printf("Player 1: %d\n", player1);
        printf("Player 2: %d\n", player2);
        printf("Dealing another card...\n");
        card1 = deck[player1];
        card2 = deck[player2];
        printf("Player 1: %d\n", card1);
        printf("Player 2: %d\n", card2);

        winner = compare(card1, card2);

        if (winner == 1) {
            player1++;
            player2--;
            printf("Player 1 wins!\n");
        } else if (winner == -1) {
            player1--;
            player2++;
            printf("Player 2 wins!\n");
        } else {
            printf("It's a tie!\n");
        }
    }

    printf("Game over!\n");
}

int main() {
    int deck[52];
    int i;
    srand(time(NULL));

    for (i = 0; i < 52; i++) {
        deck[i] = i + 1;
    }

    playWar(deck, 52);

    return 0;
}