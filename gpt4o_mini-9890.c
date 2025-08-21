//GPT-4o-mini DATASET v1.0 Category: Bingo Simulator ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

#define BINGO_SIZE 5
#define MAX_NUM 75

typedef struct {
    int numbers[BINGO_SIZE][BINGO_SIZE];
    bool marked[BINGO_SIZE][BINGO_SIZE];
} BingoCard;

void initializeBingoCard(BingoCard* card) {
    int num;
    bool found;
    int colMax[5] = {15, 30, 45, 60, 75}; // Max numbers per column: B, I, N, G, O

    srand(time(NULL)); // Seed random number generation

    for (int col = 0; col < BINGO_SIZE; col++) {
        int count = 0;
        while (count < BINGO_SIZE) {
            found = false;
            num = (rand() % colMax[col]) + (col * 15) + 1;

            // Check for duplicates and add number if not present
            for (int j = 0; j < count; j++) {
                if (card->numbers[j][col] == num) {
                    found = true;
                    break;
                }
            }

            if (!found) {
                card->numbers[count][col] = num;
                count++;
            }
        }
    }

    // Set center space to free
    card->numbers[2][2] = 0; // Free space
}

void printBingoCard(const BingoCard* card) {
    printf(" B   I   N   G   O\n");
    for (int row = 0; row < BINGO_SIZE; row++) {
        for (int col = 0; col < BINGO_SIZE; col++) {
            if (card->numbers[row][col] == 0) {
                printf(" *  ");
            } else {
                printf("%2d  ", card->numbers[row][col]);
            }
        }
        printf("\n");
    }
}

void markNumber(BingoCard* card, int num) {
    for (int row = 0; row < BINGO_SIZE; row++) {
        for (int col = 0; col < BINGO_SIZE; col++) {
            if (card->numbers[row][col] == num) {
                card->marked[row][col] = true;
            }
        }
    }
}

bool checkBingo(const BingoCard* card) {
    // Check rows and columns
    for (int i = 0; i < BINGO_SIZE; i++) {
        bool rowBingo = true;
        bool colBingo = true;
        for (int j = 0; j < BINGO_SIZE; j++) {
            if (!card->marked[i][j]) {
                rowBingo = false;
            }
            if (!card->marked[j][i]) {
                colBingo = false;
            }
        }
        if (rowBingo || colBingo) {
            return true;
        }
    }

    // Check diagonals
    bool diag1Bingo = true;
    bool diag2Bingo = true;
    for (int i = 0; i < BINGO_SIZE; i++) {
        if (!card->marked[i][i]) {
            diag1Bingo = false;
        }
        if (!card->marked[i][BINGO_SIZE - 1 - i]) {
            diag2Bingo = false;
        }
    }
    return diag1Bingo || diag2Bingo;
}

int main() {
    BingoCard playerCard;
    initializeBingoCard(&playerCard);
    printf("Your Bingo Card:\n");
    printBingoCard(&playerCard);

    int calledNumbers[MAX_NUM + 1] = {0};
    int calledCount = 0;
    int num;

    printf("Starting Bingo game! Press enter to call a number...");
    while (calledCount < MAX_NUM) {
        getchar();
        do {
            num = (rand() % 75) + 1;
        } while (calledNumbers[num]);

        calledNumbers[num] = 1;
        calledCount++;
        printf("Number called: %d\n", num);

        markNumber(&playerCard, num);
        printBingoCard(&playerCard);
        
        if (checkBingo(&playerCard)) {
            printf("BINGO! You won!\n");
            break;
        }
    }

    if (calledCount == MAX_NUM) {
        printf("No more numbers to call. Thanks for playing!\n");
    }

    return 0;
}