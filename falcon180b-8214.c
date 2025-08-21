//Falcon-180B DATASET v1.0 Category: Bingo Simulator ; Style: genious
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Function to generate a random number between 1 and n
int randInt(int n) {
    return rand() % n + 1;
}

// Function to print a bingo card
void printCard(int card[5][5]) {
    for (int i = 0; i < 5; i++) {
        for (int j = 0; j < 5; j++) {
            printf("%d ", card[i][j]);
        }
        printf("\n");
    }
}

// Function to check if a card has won
int checkWin(int card[5][5]) {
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

    int cards[10][5][5];
    int numCards = 0;

    while (numCards < 10) {
        for (int i = 0; i < 5; i++) {
            for (int j = 0; j < 5; j++) {
                cards[numCards][i][j] = randInt(15) + 1;
            }
        }
        numCards++;
    }

    int numWins = 0;
    int numCalls = 0;

    while (numWins < 10) {
        int numCalled = 0;
        for (int i = 0; i < 5; i++) {
            for (int j = 0; j < 5; j++) {
                if (cards[numCalls][i][j] == randInt(15) + 1) {
                    numCalled++;
                }
            }
        }
        if (numCalled == 15) {
            numWins++;
        }
        numCalls++;
    }

    return 0;
}