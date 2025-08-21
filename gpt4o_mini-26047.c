//GPT-4o-mini DATASET v1.0 Category: Bingo Simulator ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

#define BINGO_SIZE 5
#define MAX_NUM 75
#define MIN_NUM 1

typedef struct {
    int card[BINGO_SIZE][BINGO_SIZE];
    bool marked[BINGO_SIZE][BINGO_SIZE];
} BingoCard;

void initializeCard(BingoCard *bingo);
void printCard(BingoCard *bingo);
bool checkWin(BingoCard *bingo);
void markNumber(BingoCard *bingo, int number);
void drawNumber(int *number);
void playBingo();

int main() {
    srand(time(0)); // Seed random number generator
    playBingo();
    return 0;
}

void initializeCard(BingoCard *bingo) {
    int num, j;
    int col;

    for (int i = 0; i < BINGO_SIZE; i++) {
        col = i * (MAX_NUM / BINGO_SIZE);
        int count = 0;
        while (count < BINGO_SIZE) {
            num = rand() % (MAX_NUM / BINGO_SIZE) + col + MIN_NUM;
            bool exists = false;

            for (j = 0; j < count; j++) {
                if (bingo->card[j][i] == num) {
                    exists = true;
                    break;
                }
            }

            if (!exists) {
                bingo->card[count++][i] = num;
            }
        }
    }
    bingo->marked[BINGO_SIZE / 2][BINGO_SIZE / 2] = true; // Free space in the center
}

void printCard(BingoCard *bingo) {
    printf("\nBINGO Card:\n");
    printf(" B   I   N   G   O\n");
    
    for (int i = 0; i < BINGO_SIZE; i++) {
        for (int j = 0; j < BINGO_SIZE; j++) {
            if (bingo->marked[i][j]) {
                printf(" *  ");
            } else {
                printf("%2d  ", bingo->card[i][j]);
            }
        }
        printf("\n");
    }
}

bool checkWin(BingoCard *bingo) {
    // Check rows and columns for a win
    for (int i = 0; i < BINGO_SIZE; i++) {
        if ((bingo->marked[i][0] && bingo->marked[i][1] && bingo->marked[i][2] && bingo->marked[i][3] && bingo->marked[i][4]) ||
            (bingo->marked[0][i] && bingo->marked[1][i] && bingo->marked[2][i] && bingo->marked[3][i] && bingo->marked[4][i])) {
            return true;
        }
    }

    // Check diagonal (top-left to bottom-right)
    if (bingo->marked[0][0] && bingo->marked[1][1] && bingo->marked[2][2] && bingo->marked[3][3] && bingo->marked[4][4]) {
        return true;
    }
    
    // Check diagonal (top-right to bottom-left)
    if (bingo->marked[0][4] && bingo->marked[1][3] && bingo->marked[2][2] && bingo->marked[3][1] && bingo->marked[4][0]) {
        return true;
    }

    return false;
}

void markNumber(BingoCard *bingo, int number) {
    for (int i = 0; i < BINGO_SIZE; i++) {
        for (int j = 0; j < BINGO_SIZE; j++) {
            if (bingo->card[i][j] == number) {
                bingo->marked[i][j] = true;
            }
        }
    }
}

void drawNumber(int *number) {
    *number = rand() % MAX_NUM + MIN_NUM;
}

void playBingo() {
    BingoCard bingo;
    initializeCard(&bingo);
    int number;
    bool won = false;

    while (!won) {
        drawNumber(&number);
        printf("\nNumber drawn: %d\n", number);

        markNumber(&bingo, number);
        printCard(&bingo);

        won = checkWin(&bingo);
        if (won) {
            printf("\nBINGO! You've won!\n");
        }
    }
}