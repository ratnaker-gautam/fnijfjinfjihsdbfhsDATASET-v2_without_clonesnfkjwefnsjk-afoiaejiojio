//GPT-4o-mini DATASET v1.0 Category: Bingo Simulator ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 5 // Size of the Bingo card
#define MAX_NUM 75 // Maximum number for Bingo

typedef struct {
    int number;
    int marked; // 1 if marked, 0 if not
} BingoCell;

typedef struct {
    BingoCell card[SIZE][SIZE];
} BingoCard;

void initializeBingoCard(BingoCard *bingoCard) {
    int num;
    int counts[MAX_NUM + 1] = {0}; // Count occurrences
    
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            do {
                num = rand() % MAX_NUM + 1;

                // Ensure we don't pick the same number twice
            } while (counts[num] >= 1);
            
            counts[num]++;
            bingoCard->card[i][j].number = num;
            bingoCard->card[i][j].marked = 0; // Initial marking is 0
        }
    }

    // Set the center of the card as a free space
    bingoCard->card[SIZE/2][SIZE/2].marked = 1;
}

void printBingoCard(BingoCard bingoCard) {
    printf("BINGO CARD:\n");
    printf("-------------------------\n");
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (bingoCard.card[i][j].marked)
                printf("[X]   ");
            else
                printf("[%2d]  ", bingoCard.card[i][j].number);
        }
        printf("\n");
    }
    printf("-------------------------\n");
}

void markNumber(BingoCard *bingoCard, int numberToMark) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (bingoCard->card[i][j].number == numberToMark) {
                bingoCard->card[i][j].marked = 1;
                printf("Marked Number: %d\n", numberToMark);
                return;
            }
        }
    }
    printf("Number %d not found on Bingo card.\n", numberToMark);
}

int checkBingo(BingoCard bingoCard) {
    // Check rows
    for (int i = 0; i < SIZE; i++) {
        int rowBingo = 1; // Assume Bingo
        for (int j = 0; j < SIZE; j++) {
            if (!bingoCard.card[i][j].marked) {
                rowBingo = 0;
                break;
            }
        }
        if (rowBingo) return 1; // Winner found in rows
    }

    // Check columns
    for (int j = 0; j < SIZE; j++) {
        int colBingo = 1; // Assume Bingo
        for (int i = 0; i < SIZE; i++) {
            if (!bingoCard.card[i][j].marked) {
                colBingo = 0;
                break;
            }
        }
        if (colBingo) return 1; // Winner found in columns
    }

    // Check diagonals
    int diag1Bingo = 1, diag2Bingo = 1;
    for (int i = 0; i < SIZE; i++) {
        if (!bingoCard.card[i][i].marked) diag1Bingo = 0;
        if (!bingoCard.card[i][SIZE - 1 - i].marked) diag2Bingo = 0;
    }
    if (diag1Bingo || diag2Bingo) return 1; // Winner found in diagonals
   
    return 0; // No Bingo found
}

int main() {
    srand(time(NULL)); // Seed for randomness
    BingoCard bingoCard;
    initializeBingoCard(&bingoCard);
    
    printf("Welcome to the Bingo Simulator!\n");
    printBingoCard(bingoCard);
    
    while (1) {
        int draw;
        printf("Enter a number to mark on your Bingo card (1-75) or 0 to exit: ");
        scanf("%d", &draw);
        if (draw == 0) {
            printf("Exiting the game. Thanks for playing!\n");
            break;
        }

        if (draw < 1 || draw > 75) {
            printf("Invalid number! Please enter a number between 1 and 75.\n");
            continue;
        }

        markNumber(&bingoCard, draw);
        printBingoCard(bingoCard);

        if (checkBingo(bingoCard)) {
            printf("BINGO! You have won!\n");
            break;
        }
    }

    return 0;
}