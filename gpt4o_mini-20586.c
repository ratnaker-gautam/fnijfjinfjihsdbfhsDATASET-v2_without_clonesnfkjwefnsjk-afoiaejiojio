//GPT-4o-mini DATASET v1.0 Category: Bingo Simulator ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>
#include <string.h>

#define SIZE 5
#define MAX_NUM 75
#define NUM_COUNT 24

void printCard(int card[SIZE][SIZE]) {
    printf("\nBingo Card:\n");
    printf(" B   I   N   G   O\n");
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (j == 2 && i == 2) {
                printf(" *  "); // Free space
            } else {
                printf("%2d  ", card[i][j]);
            }
        }
        printf("\n");
    }
}

void generateCard(int card[SIZE][SIZE]) {
    int col_min[] = {1, 16, 31, 46, 61}; 
    int col_max[] = {15, 30, 45, 60, 75};
    bool selected[MAX_NUM + 1] = {false};

    for (int col = 0; col < SIZE; col++) {
        int num_selected = 0;
        while (num_selected < 5) {
            int num = rand() % (col_max[col] - col_min[col] + 1) + col_min[col];
            if (!selected[num]) {
                selected[num] = true;
                card[num_selected][col] = num;
                num_selected++;
            }
        }
    }
    card[2][2] = 0; // Free space
}

void markCard(int card[SIZE][SIZE], int number) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (card[i][j] == number) {
                card[i][j] = 0; // Mark with zero
            }
        }
    }
}

bool checkWin(int card[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; i++) {
        if (card[i][0] == 0 && card[i][1] == 0 && card[i][2] == 0 &&
            card[i][3] == 0 && card[i][4] == 0) {
            return true; // Check rows
        }
        
        if (card[0][i] == 0 && card[1][i] == 0 && card[2][i] == 0 &&
            card[3][i] == 0 && card[4][i] == 0) {
            return true; // Check columns
        }
    }
    
    // Check diagonals
    if (card[0][0] == 0 && card[1][1] == 0 && card[2][2] == 0 &&
        card[3][3] == 0 && card[4][4] == 0) {
        return true;
    }

    if (card[0][4] == 0 && card[1][3] == 0 && card[2][2] == 0 &&
        card[3][1] == 0 && card[4][0] == 0) {
        return true;
    }

    return false;
}

int main() {
    srand(time(NULL));
    int playerCard[SIZE][SIZE];
    int computerCard[SIZE][SIZE];
    int numberCalled;
    bool gameOn = true;

    generateCard(playerCard);
    generateCard(computerCard);

    printCard(playerCard);
    printf("\n\nComputer's Bingo Card (hidden):\n");
    for (int i = 0; i < SIZE; i++) printf(" *   *   *   *   *   \n");

    while (gameOn) {
        numberCalled = rand() % MAX_NUM + 1;
        printf("\nNumber called: %d\n", numberCalled);

        markCard(playerCard, numberCalled);
        markCard(computerCard, numberCalled);

        if (checkWin(playerCard)) {
            printf("You win!\n");
            printCard(playerCard);
            gameOn = false;
        } else if (checkWin(computerCard)) {
            printf("Computer wins!\n");
            gameOn = false;
        }

        printf("\nCurrent Player's Card:\n");
        printCard(playerCard);
        printf("\nCurrent Computer's Card (hidden):\n");
        for (int i = 0; i < SIZE; i++) printf(" *   *   *   *   *   \n");
    }

    return 0;
}