//Falcon-180B DATASET v1.0 Category: Bingo Simulator ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Function to generate a random number between min and max
int randInt(int min, int max) {
    return rand() % (max - min + 1) + min;
}

// Function to print the bingo card
void printCard(int card[5][5]) {
    for (int i = 0; i < 5; i++) {
        for (int j = 0; j < 5; j++) {
            printf("%d ", card[i][j]);
        }
        printf("\n");
    }
}

// Function to check if the card is a winner
int checkWinner(int card[5][5]) {
    for (int i = 0; i < 5; i++) {
        if (card[i][0] == card[i][1] && card[i][1] == card[i][2] && card[i][2] == card[i][3] && card[i][3] == card[i][4]) {
            return 1;
        }
        if (card[0][i] == card[1][i] && card[1][i] == card[2][i] && card[2][i] == card[3][i] && card[3][i] == card[4][i]) {
            return 1;
        }
    }
    if (card[0][0] == card[1][1] && card[1][1] == card[2][2] && card[2][2] == card[3][3] && card[3][3] == card[4][4]) {
        return 1;
    }
    if (card[0][4] == card[1][3] && card[1][3] == card[2][2] && card[2][2] == card[3][1] && card[3][1] == card[4][0]) {
        return 1;
    }
    return 0;
}

int main() {
    srand(time(0));

    // Initialize the bingo card with random numbers
    int card[5][5] = {{0, 0, 0, 0, 0}, {0, 0, 0, 0, 0}, {0, 0, 0, 0, 0}, {0, 0, 0, 0, 0}, {0, 0, 0, 0, 0}};
    for (int i = 0; i < 5; i++) {
        for (int j = 0; j < 5; j++) {
            card[i][j] = randInt(1, 75);
        }
    }

    // Print the initial bingo card
    printf("Initial Bingo Card:\n");
    printCard(card);

    // Simulate the game by calling a random number between 1 and 75
    int num = randInt(1, 75);
    while (!checkWinner(card)) {
        int row = randInt(0, 4);
        int col = randInt(0, 4);
        if (card[row][col] == num) {
            card[row][col] = -1;
        }
    }

    // Print the final bingo card and announce if there is a winner
    printf("\nFinal Bingo Card:\n");
    printCard(card);
    if (checkWinner(card)) {
        printf("We have a winner!\n");
    } else {
        printf("No winner this time.\n");
    }

    return 0;
}