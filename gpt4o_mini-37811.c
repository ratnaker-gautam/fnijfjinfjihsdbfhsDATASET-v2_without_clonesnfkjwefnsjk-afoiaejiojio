//GPT-4o-mini DATASET v1.0 Category: Bingo Simulator ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

#define BINGO_SIZE 5
#define NUM_CALLS 75

void initializeBingoCard(int card[BINGO_SIZE][BINGO_SIZE]);
void printBingoCard(int card[BINGO_SIZE][BINGO_SIZE]);
bool checkBingo(int card[BINGO_SIZE][BINGO_SIZE]);
void markNumber(int card[BINGO_SIZE][BINGO_SIZE], int number);
bool numberExistsInCard(int card[BINGO_SIZE][BINGO_SIZE], int number);
void generateRandomCalls(int calls[], int size);
void printCalledNumbers(int calls[], int size);

int main() {
    int bingoCard[BINGO_SIZE][BINGO_SIZE];
    int calledNumbers[NUM_CALLS] = {0};
    initializeBingoCard(bingoCard);
    
    printf("Your Bingo Card:\n");
    printBingoCard(bingoCard);
    
    printf("\nCalling numbers...\n");
    
    generateRandomCalls(calledNumbers, NUM_CALLS);
    
    for (int i = 0; i < NUM_CALLS; i++) {
        printf("Number called: %d\n", calledNumbers[i]);
        markNumber(bingoCard, calledNumbers[i]);
        printBingoCard(bingoCard);
        
        if (checkBingo(bingoCard)) {
            printf("BINGO! You've won!\n");
            break;
        }
    }
    
    return 0;
}

void initializeBingoCard(int card[BINGO_SIZE][BINGO_SIZE]) {
    srand(time(NULL));
    int numbers[NUM_CALLS] = {0};
    
    // Populate the numbers for Bingo Card within ranges
    for (int col = 0; col < BINGO_SIZE; col++) {
        int min = col * 15 + 1;
        int max = (col + 1) * 15;
        for (int row = 0; row < BINGO_SIZE; row++) {
            int num = (rand() % (max - min + 1)) + min;
            while (numberExistsInCard(card, num) || numbers[num - 1]) {
                num = (rand() % (max - min + 1)) + min;
            }
            card[row][col] = num;
            numbers[num - 1] = 1;
        }
    }
    card[2][2] = 0;  // Free space
}

bool numberExistsInCard(int card[BINGO_SIZE][BINGO_SIZE], int number) {
    for (int row = 0; row < BINGO_SIZE; row++) {
        for (int col = 0; col < BINGO_SIZE; col++) {
            if (card[row][col] == number) {
                return true;
            }
        }
    }
    return false;
}

void printBingoCard(int card[BINGO_SIZE][BINGO_SIZE]) {
    printf(" B   I   N   G   O\n");
    for (int row = 0; row < BINGO_SIZE; row++) {
        for (int col = 0; col < BINGO_SIZE; col++) {
            if (card[row][col] == 0) {
                printf(" *  ");
            } else {
                printf("%2d  ", card[row][col]);
            }
        }
        printf("\n");
    }
}

void markNumber(int card[BINGO_SIZE][BINGO_SIZE], int number) {
    for (int row = 0; row < BINGO_SIZE; row++) {
        for (int col = 0; col < BINGO_SIZE; col++) {
            if (card[row][col] == number) {
                card[row][col] = 0;  // Mark as called
            }
        }
    }
}

bool checkBingo(int card[BINGO_SIZE][BINGO_SIZE]) {
    // Check rows and columns
    for (int i = 0; i < BINGO_SIZE; i++) {
        if ((card[i][0] == 0 && card[i][1] == 0 && card[i][2] == 0 && card[i][3] == 0 && card[i][4] == 0) ||
            (card[0][i] == 0 && card[1][i] == 0 && card[2][i] == 0 && card[3][i] == 0 && card[4][i] == 0)) {
            return true;
        }
    }

    // Check diagonals
    if ((card[0][0] == 0 && card[1][1] == 0 && card[2][2] == 0 && card[3][3] == 0 && card[4][4] == 0) ||
        (card[0][4] == 0 && card[1][3] == 0 && card[2][2] == 0 && card[3][1] == 0 && card[4][0] == 0)) {
        return true;
    }

    return false;
}

void generateRandomCalls(int calls[], int size) {
    bool called[NUM_CALLS] = {false};
    for (int i = 0; i < size; i++) {
        int randNum;
        do {
            randNum = rand() % NUM_CALLS + 1;
        } while (called[randNum - 1]);
        calls[i] = randNum;
        called[randNum - 1] = true;
    }
}

void printCalledNumbers(int calls[], int size) {
    printf("Called Numbers: ");
    for (int i = 0; i < size; i++) {
        if (calls[i] != 0) {
            printf("%d ", calls[i]);
        }
    }
    printf("\n");
}