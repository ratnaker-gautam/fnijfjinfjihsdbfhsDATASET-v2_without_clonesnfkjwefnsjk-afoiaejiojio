//Falcon-180B DATASET v1.0 Category: Bingo Simulator ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void printBingoCard(int card[5][5]) {
    for (int i = 0; i < 5; i++) {
        for (int j = 0; j < 5; j++) {
            printf("%d ", card[i][j]);
        }
        printf("\n");
    }
}

int checkWin(int card[5][5]) {
    // Check rows
    for (int i = 0; i < 5; i++) {
        if (card[i][0] == card[i][1] && card[i][1] == card[i][2] && card[i][2] == card[i][3] && card[i][3] == card[i][4]) {
            return 1;
        }
    }

    // Check columns
    for (int j = 0; j < 5; j++) {
        if (card[0][j] == card[1][j] && card[1][j] == card[2][j] && card[2][j] == card[3][j] && card[3][j] == card[4][j]) {
            return 1;
        }
    }

    // Check diagonals
    if (card[0][0] == card[1][1] && card[1][1] == card[2][2] && card[2][2] == card[3][3] && card[3][3] == card[4][4]) {
        return 1;
    }

    if (card[0][4] == card[1][3] && card[1][3] == card[2][2] && card[2][2] == card[3][1] && card[3][1] == card[4][0]) {
        return 1;
    }

    return 0;
}

int main() {
    srand(time(NULL));

    int card[5][5];

    // Initialize card with random numbers between 1 and 15
    for (int i = 0; i < 5; i++) {
        for (int j = 0; j < 5; j++) {
            card[i][j] = rand() % 15 + 1;
        }
    }

    // Print initial bingo card
    printf("Initial bingo card:\n");
    printBingoCard(card);

    // Check if there's a winner
    int winner = checkWin(card);

    if (winner) {
        printf("\nWe have a winner!\n");
    } else {
        printf("\nNo winner yet.\n");
    }

    return 0;
}