//GPT-4o-mini DATASET v1.0 Category: Bingo Simulator ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

#define BINGO_SIZE 5
#define MAX_NUMBER 75

typedef struct {
    int numbers[BINGO_SIZE][BINGO_SIZE];
    bool marked[BINGO_SIZE][BINGO_SIZE];
} BingoCard;

void initializeBingoCard(BingoCard *card) {
    int usedNumbers[MAX_NUMBER + 1] = {0};
    int rangeStart, rangeEnd;
    
    for (int col = 0; col < BINGO_SIZE; col++) {
        rangeStart = col * 15 + 1;
        rangeEnd = rangeStart + 14;
        
        for (int row = 0; row < BINGO_SIZE; row++) {
            int num;
            do {
                num = rand() % (rangeEnd - rangeStart + 1) + rangeStart;
            } while (usedNumbers[num]);
            
            usedNumbers[num] = 1;
            card->numbers[row][col] = num;
            card->marked[row][col] = false;
        }
    }
    card->marked[2][2] = true; // Free space in the center
}

void printBingoCard(BingoCard *card) {
    printf(" B    I    N    G    O\n");
    for (int row = 0; row < BINGO_SIZE; row++) {
        for (int col = 0; col < BINGO_SIZE; col++) {
            if (card->marked[row][col]) {
                printf(" *   ");
            } else {
                printf("%-4d ", card->numbers[row][col]);
            }
        }
        printf("\n");
    }
}

bool checkBingo(BingoCard *card) {
    for (int i = 0; i < BINGO_SIZE; i++) {
        // Check rows and columns for a win
        if (card->marked[i][0] && card->marked[i][1] && card->marked[i][2] && card->marked[i][3] && card->marked[i][4])
            return true;
        if (card->marked[0][i] && card->marked[1][i] && card->marked[2][i] && card->marked[3][i] && card->marked[4][i])
            return true;
    }
    
    // Check diagonals for a win
    if (card->marked[0][0] && card->marked[1][1] && card->marked[2][2] && card->marked[3][3] && card->marked[4][4])
        return true;
    if (card->marked[0][4] && card->marked[1][3] && card->marked[2][2] && card->marked[3][1] && card->marked[4][0])
        return true;

    return false;
}

void drawNumber(int *drawnNumbers, int *lastDrawn) {
    int number;
    do {
        number = rand() % MAX_NUMBER + 1;
    } while (drawnNumbers[number]);
    
    drawnNumbers[number] = 1; // Mark it as drawn
    *lastDrawn = number;
    printf("Drawn number: %d\n", number);
}

void markNumber(BingoCard *card, int number) {
    for (int row = 0; row < BINGO_SIZE; row++) {
        for (int col = 0; col < BINGO_SIZE; col++) {
            if (card->numbers[row][col] == number) {
                card->marked[row][col] = true;
                return;
            }
        }
    }
}

int main() {
    srand(time(NULL));
    
    BingoCard playerCard;
    BingoCard *card = &playerCard;

    initializeBingoCard(card);
    printBingoCard(card);

    int drawnNumbers[MAX_NUMBER + 1] = {0};
    int lastDrawn = 0;
    int turns = 0;

    while (!checkBingo(card) && turns < MAX_NUMBER) {
        drawNumber(drawnNumbers, &lastDrawn);
        markNumber(card, lastDrawn);
        printBingoCard(card);
        turns++;
    }

    if (checkBingo(card)) {
        printf("Bingo! You've won!\n");
    } else {
        printf("No Bingo after %d turns.\n", turns);
    }

    return 0;
}