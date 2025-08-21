//GPT-4o-mini DATASET v1.0 Category: Bingo Simulator ; Style: Donald Knuth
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
    int columnBounds[5][2] = {
        {1, 15},   // B
        {16, 30},  // I
        {31, 45},  // N
        {46, 60},  // G
        {61, 75}   // O
    };

    for (int col = 0; col < BINGO_SIZE; col++) {
        int count = 0;
        while (count < BINGO_SIZE) {
            int number = rand() % (columnBounds[col][1] - columnBounds[col][0] + 1) + columnBounds[col][0];
            bool alreadyExists = false;
            for (int checkRow = 0; checkRow < count; checkRow++) {
                if (card->numbers[checkRow][col] == number) {
                    alreadyExists = true;
                    break;
                }
            }
            if (!alreadyExists) {
                card->numbers[count][col] = number;
                count++;
            }
        }
    }
    card->numbers[2][2] = 0; // Center space is a free space
}

void printBingoCard(const BingoCard *card) {
    printf(" B   I   N   G   O\n");
    for (int row = 0; row < BINGO_SIZE; row++) {
        for (int col = 0; col < BINGO_SIZE; col++) {
            if (card->numbers[row][col] == 0) {
                printf(" *  "); // Marked free space
            } else {
                printf("%2d  ", card->numbers[row][col]);
            }
        }
        printf("\n");
    }
}

void markNumber(BingoCard *card, int number) {
    for (int row = 0; row < BINGO_SIZE; row++) {
        for (int col = 0; col < BINGO_SIZE; col++) {
            if (card->numbers[row][col] == number) {
                card->marked[row][col] = true;
                printf("Number %d has been marked!\n", number);
            }
        }
    }
}

bool checkBingo(const BingoCard *card) {
    // Check rows and columns
    for (int i = 0; i < BINGO_SIZE; i++) {
        if ((card->marked[i][0] && card->marked[i][1] && card->marked[i][2] &&
             card->marked[i][3] && card->marked[i][4]) || 
            (card->marked[0][i] && card->marked[1][i] && card->marked[2][i] &&
             card->marked[3][i] && card->marked[4][i])) {
            return true; // Bingo found
        }
    }
    // Check diagonals
    if ((card->marked[0][0] && card->marked[1][1] && card->marked[2][2] &&
         card->marked[3][3] && card->marked[4][4]) || 
        (card->marked[0][4] && card->marked[1][3] && card->marked[2][2] &&
         card->marked[3][1] && card->marked[4][0])) {
        return true; // Bingo found
    }
    return false; // No Bingo
}

void generateNumber(int *currentNumber) {
    static bool drawn[MAX_NUMBER + 1] = { false };
    *currentNumber = (rand() % MAX_NUMBER) + 1;
    while (drawn[*currentNumber]) {
        *currentNumber = (rand() % MAX_NUMBER) + 1;
    }
    drawn[*currentNumber] = true;
    printf("Next number is: %d\n", *currentNumber);
}

int main() {
    srand(time(NULL));
    BingoCard playerCard = {0};
    initializeBingoCard(&playerCard);
    printBingoCard(&playerCard);
    
    int currentNumber;
    bool bingo = false;

    while (!bingo) {
        generateNumber(&currentNumber);
        markNumber(&playerCard, currentNumber);
        bingo = checkBingo(&playerCard);
        if (bingo) {
            printf("BINGO! You've won!\n");
        } else {
            printBingoCard(&playerCard);
        }
        // Uncomment below line to slow the game down for better viewing.
        // sleep(1);
    }

    return 0;
}