//GPT-4o-mini DATASET v1.0 Category: Bingo Simulator ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

#define SIZE 5
#define MAX_NUM 75

typedef struct {
    int card[SIZE][SIZE];
    bool marked[SIZE][SIZE];
} BingoCard;

void initializeBingoCard(BingoCard *card);
void printBingoCard(BingoCard *card);
void drawNumber(int *drawnNumbers, int *turn);
bool checkWin(BingoCard *card);
void markNumber(BingoCard *card, int number);

int main() {
    srand(time(NULL));
    int drawnNumbers[MAX_NUM] = {0};
    int turn = 0;

    BingoCard playerCard;
    initializeBingoCard(&playerCard);
    
    printf("Your Bingo Card:\n");
    printBingoCard(&playerCard);

    while (true) {
        drawNumber(drawnNumbers, &turn);
        printf("Number Drawn: %d\n", turn);
        
        markNumber(&playerCard, turn);
        printBingoCard(&playerCard);

        if (checkWin(&playerCard)) {
            printf("Bingo! You win!\n");
            break;
        }
    }

    return 0;
}

void initializeBingoCard(BingoCard *card) {
    int numCount[MAX_NUM] = {0};
    for (int col = 0; col < SIZE; col++) {
        for (int row = 0; row < SIZE; row++) {
            int num;
            do {
                num = (col * 15) + (rand() % 15) + 1;
            } while (numCount[num] > 0);
            numCount[num] = 1;
            card->card[row][col] = num;
            card->marked[row][col] = false;
        }
    }
    card->marked[2][2] = true; // Free space in the center
}

void printBingoCard(BingoCard *card) {
    printf(" B   I   N   G   O\n");
    for (int row = 0; row < SIZE; row++) {
        for (int col = 0; col < SIZE; col++) {
            if (card->marked[row][col]) {
                printf(" *  ");
            } else {
                printf("%2d  ", card->card[row][col]);
            }
        }
        printf("\n");
    }
    printf("\n");
}

void drawNumber(int *drawnNumbers, int *turn) {
    int number;
    do {
        number = (rand() % MAX_NUM) + 1;
    } while (drawnNumbers[number - 1]);
    drawnNumbers[number - 1] = 1;
    *turn = number;
}

void markNumber(BingoCard *card, int number) {
    for (int row = 0; row < SIZE; row++) {
        for (int col = 0; col < SIZE; col++) {
            if (card->card[row][col] == number) {
                card->marked[row][col] = true;
            }
        }
    }
}

bool checkWin(BingoCard *card) {
    // Check rows and columns
    for (int i = 0; i < SIZE; i++) {
        bool rowWin = true;
        bool colWin = true;
        for (int j = 0; j < SIZE; j++) {
            if (!card->marked[i][j]) rowWin = false;
            if (!card->marked[j][i]) colWin = false;
        }
        if (rowWin || colWin) return true;
    }

    // Check diagonals
    bool diagWin1 = true, diagWin2 = true;
    for (int i = 0; i < SIZE; i++) {
        if (!card->marked[i][i]) diagWin1 = false;
        if (!card->marked[i][SIZE - i - 1]) diagWin2 = false;
    }

    return diagWin1 || diagWin2;
}