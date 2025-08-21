//GPT-4o-mini DATASET v1.0 Category: Bingo Simulator ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BINGO_SIZE 5       // Bingo card size
#define MAX_NUM 75         // Maximum number for Bingo
#define NUMS_PER_ROW 5     // Numbers per row in Bingo card

typedef struct {
    int card[BINGO_SIZE][BINGO_SIZE]; // Bingo card matrix
    int marked[BINGO_SIZE][BINGO_SIZE]; // To mark called numbers
} BingoCard;

void initializeCard(BingoCard *bingoCard);
void printCard(BingoCard *bingoCard);
void markNumber(BingoCard *bingoCard, int number);
int checkBingo(BingoCard *bingoCard);
void drawNumbers(int *drawnNumbers);
void playBingo(BingoCard *bingoCard);

int main() {
    printf("Welcome to the SHOCKING Bingo Simulator!\n");
    printf("Prepare yourself for a thrilling game!\n");

    BingoCard playerCard;
    int drawnNumbers[MAX_NUM + 1] = {0}; // Array to keep track of drawn numbers

    initializeCard(&playerCard);
    printf("Your Bingo card is ready:\n");
    printCard(&playerCard);

    playBingo(&playerCard);
    return 0;
}

void initializeCard(BingoCard *bingoCard) {
    int i, j;
    int num;

    srand(time(NULL));

    for (i = 0; i < BINGO_SIZE; i++) {
        for (j = 0; j < BINGO_SIZE; j++) {
            // Generate unique random numbers
            do {
                num = rand() % MAX_NUM + 1;
            } while (numExists(num, bingoCard, i, j)); // Check if number already exists
            bingoCard->card[i][j] = num;
            bingoCard->marked[i][j] = 0; // Unmarked initially
        }
    }
    bingoCard->card[2][2] = 0; // Free space in the center
}

int numExists(int num, BingoCard *bingoCard, int row, int col) {
    for (int i = 0; i < BINGO_SIZE; i++) {
        for (int j = 0; j < BINGO_SIZE; j++) {
            if (bingoCard->card[i][j] == num) {
                return 1; // Number exists
            }
        }
    }
    return 0; // Number does not exist
}

void printCard(BingoCard *bingoCard) {
    printf(" B   I   N   G   O\n");
    for (int i = 0; i < BINGO_SIZE; i++) {
        for (int j = 0; j < BINGO_SIZE; j++) {
            if (bingoCard->card[i][j] == 0) {
                printf(" *  "); // Free space
            } else {
                printf("%2d  ", bingoCard->card[i][j]); // Print number
            }
        }
        printf("\n");
    }
}

void markNumber(BingoCard *bingoCard, int number) {
    for (int i = 0; i < BINGO_SIZE; i++) {
        for (int j = 0; j < BINGO_SIZE; j++) {
            if (bingoCard->card[i][j] == number) {
                bingoCard->marked[i][j] = 1; // Mark the number
            }
        }
    }
}

int checkBingo(BingoCard *bingoCard) {
    // Check rows
    for (int i = 0; i < BINGO_SIZE; i++) {
        int count = 0;
        for (int j = 0; j < BINGO_SIZE; j++) {
            if (bingoCard->marked[i][j] == 1) count++;
        }
        if (count == BINGO_SIZE) return 1; // Bingo in row
    }

    // Check columns
    for (int j = 0; j < BINGO_SIZE; j++) {
        int count = 0;
        for (int i = 0; i < BINGO_SIZE; i++) {
            if (bingoCard->marked[i][j] == 1) count++;
        }
        if (count == BINGO_SIZE) return 1; // Bingo in column
    }

    // Check diagonals
    int count1 = 0, count2 = 0;
    for (int i = 0; i < BINGO_SIZE; i++) {
        if (bingoCard->marked[i][i] == 1) count1++; // Primary diagonal
        if (bingoCard->marked[i][BINGO_SIZE-i-1] == 1) count2++; // Secondary diagonal
    }

    if (count1 == BINGO_SIZE || count2 == BINGO_SIZE) return 1; // Bingo in diagonal

    return 0; // No Bingo
}

void drawNumbers(int *drawnNumbers) {
    printf("Drawing numbers...\n");
    for (int i = 1; i <= MAX_NUM; i++) {
        int number = rand() % MAX_NUM + 1;
        if (!drawnNumbers[number]) {
            drawnNumbers[number] = 1; // Mark number as drawn
            printf("Number drawn: %d\n", number);
            return;
        }
    }
}

void playBingo(BingoCard *bingoCard) {
    int drawnNumbers[MAX_NUM + 1] = {0}; // Array to keep track of drawn numbers
    int bingo = 0;

    while (!bingo) {
        int number = rand() % MAX_NUM + 1; // Generate a random number to draw
        printf("Drawing number: %d...\n", number);
        markNumber(bingoCard, number); // Mark drawn number in card
        printCard(bingoCard); // Show updated card

        bingo = checkBingo(bingoCard); // Check for bingo
        if (bingo) {
            printf("BINGO!!!!!!! You’ve won the game! 🥳\n");
            break;
        }
    }
}