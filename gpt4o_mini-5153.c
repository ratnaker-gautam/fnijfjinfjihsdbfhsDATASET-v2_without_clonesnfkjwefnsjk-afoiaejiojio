//GPT-4o-mini DATASET v1.0 Category: Bingo Simulator ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

#define BINGO_ROWS 5
#define BINGO_COLS 5
#define NUMBER_POOL_SIZE 75

typedef struct {
    int card[BINGO_ROWS][BINGO_COLS];
    bool marked[BINGO_ROWS][BINGO_COLS];
} BingoCard;

void initializeBingoCard(BingoCard* card) {
    int numbersInColumn[5] = {15, 30, 45, 60, 75};
    int selectedNumbers[NUMBER_POOL_SIZE] = {0};
    int numCount = 0;

    for (int col = 0; col < BINGO_COLS; col++) {
        for (int j = 0; j < BINGO_ROWS; j++) {
            int randomNum;
            do {
                randomNum = (rand() % numbersInColumn[col]) + (col * 15 + 1);
            } while (selectedNumbers[randomNum - 1] != 0);

            selectedNumbers[randomNum - 1] = 1;
            card->card[j][col] = randomNum;
            card->marked[j][col] = false;
        }
    }

    card->marked[2][2] = true; // Center space is free
    card->card[2][2] = 0; // Represent free space as 0
}

void printBingoCard(const BingoCard* card) {
    printf(" B   I   N   G   O\n");
    for (int i = 0; i < BINGO_ROWS; i++) {
        for (int j = 0; j < BINGO_COLS; j++) {
            if (card->marked[i][j]) {
                printf(" *  ");
            } else if (card->card[i][j] == 0) {
                printf("    ");
            } else {
                printf("%-3d ", card->card[i][j]);
            }
        }
        printf("\n");
    }
    printf("\n");
}

void markNumber(BingoCard* card, int number) {
    for (int i = 0; i < BINGO_ROWS; i++) {
        for (int j = 0; j < BINGO_COLS; j++) {
            if (card->card[i][j] == number) {
                card->marked[i][j] = true;
            }
        }
    }
}

bool checkBingo(const BingoCard* card) {
    for (int i = 0; i < BINGO_ROWS; i++) {
        if (card->marked[i][0] && card->marked[i][1] && card->marked[i][2] && card->marked[i][3] && card->marked[i][4])
            return true; // Check rows
        if (card->marked[0][i] && card->marked[1][i] && card->marked[2][i] && card->marked[3][i] && card->marked[4][i])
            return true; // Check columns
    }

    // Check diagonals
    if (card->marked[0][0] && card->marked[1][1] && card->marked[2][2] && card->marked[3][3] && card->marked[4][4])
        return true;

    if (card->marked[0][4] && card->marked[1][3] && card->marked[2][2] && card->marked[3][1] && card->marked[4][0])
        return true;

    return false;
}

int main() {
    srand(time(NULL));
    BingoCard playerCard;
    initializeBingoCard(&playerCard);

    printf("Your Bingo Card:\n");
    printBingoCard(&playerCard);

    int drawnNumbers[NUMBER_POOL_SIZE] = {0};
    int drawnCount = 0;

    while (true) {
        int number;
        do {
            number = rand() % NUMBER_POOL_SIZE + 1;
        } while (drawnNumbers[number - 1] != 0);
        
        drawnNumbers[number - 1] = 1;
        drawnCount++;
        
        printf("Drawn Number: %d\n", number);
        markNumber(&playerCard, number);

        printBingoCard(&playerCard);

        if (checkBingo(&playerCard)) {
            printf("BINGO! You won!\n");
            break;
        }
        
        if (drawnCount >= NUMBER_POOL_SIZE) {
            printf("All numbers drawn. No winners.\n");
            break;
        }
        
        printf("Press Enter to continue to the next draw...\n");
        getchar();
    }

    return 0;
}