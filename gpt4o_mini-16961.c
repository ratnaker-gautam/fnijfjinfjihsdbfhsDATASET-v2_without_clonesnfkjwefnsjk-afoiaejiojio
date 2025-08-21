//GPT-4o-mini DATASET v1.0 Category: Bingo Simulator ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

#define BINGO_SIZE 5
#define MAX_NUMBER 75

void generateBingoCard(int card[BINGO_SIZE][BINGO_SIZE]) {
    int num;
    bool exists;
    for (int col = 0; col < BINGO_SIZE; col++) {
        int lowest = col * 15 + 1;
        int highest = lowest + 14;
        for (int row = 0; row < BINGO_SIZE; row++) {
            do {
                exists = false;
                num = rand() % (highest - lowest + 1) + lowest;
                for (int r = 0; r < row; r++) {
                    if (card[r][col] == num) {
                        exists = true;
                        break;
                    }
                }
            } while (exists);
            card[row][col] = num;
        }
    }
    card[2][2] = 0; // Free space in the center
}

void printBingoCard(int card[BINGO_SIZE][BINGO_SIZE]) {
    printf("\n B   I   N   G   O\n");
    for (int row = 0; row < BINGO_SIZE; row++) {
        for (int col = 0; col < BINGO_SIZE; col++) {
            if (card[row][col] == 0)
                printf(" *  ");
            else
                printf("%2d  ", card[row][col]);
        }
        printf("\n");
    }
}

bool checkWin(int card[BINGO_SIZE][BINGO_SIZE]) {
    // Check rows
    for (int row = 0; row < BINGO_SIZE; row++) {
        if ((row == 2 && card[row][2] == 0) || (row != 2 && card[row][0] == 0 && 
            card[row][1] == 0 && card[row][2] == 0 && card[row][3] == 0 && card[row][4] == 0))
            return true;
    }
    // Check columns
    for (int col = 0; col < BINGO_SIZE; col++) {
        if (card[0][col] == 0 && card[1][col] == 0 && card[2][col] == 0 && 
            card[3][col] == 0 && card[4][col] == 0)
            return true;
    }
    // Check diagonals
    if ((card[0][0] == 0 && card[1][1] == 0 && card[2][2] == 0 && 
         card[3][3] == 0 && card[4][4] == 0) ||
        (card[0][4] == 0 && card[1][3] == 0 && card[2][2] == 0 && 
         card[3][1] == 0 && card[4][0] == 0))
        return true;

    return false;
}

void markNumber(int card[BINGO_SIZE][BINGO_SIZE], int number) {
    for (int row = 0; row < BINGO_SIZE; row++) {
        for (int col = 0; col < BINGO_SIZE; col++) {
            if (card[row][col] == number) {
                card[row][col] = 0;
                return;
            }
        }
    }
}

int main() {
    srand(time(NULL));
    int bingoCard[BINGO_SIZE][BINGO_SIZE];
    int numberDrawn;
    bool won = false;

    generateBingoCard(bingoCard);
    printBingoCard(bingoCard);

    while (!won) {
        numberDrawn = rand() % MAX_NUMBER + 1;
        printf("\nNumber drawn: %d\n", numberDrawn);
        markNumber(bingoCard, numberDrawn);
        printBingoCard(bingoCard);
        won = checkWin(bingoCard);
        if (won) {
            printf("\nBingo! You've won!\n");
        }
        getchar(); // Pause before next draw
    }
    
    return 0;
}