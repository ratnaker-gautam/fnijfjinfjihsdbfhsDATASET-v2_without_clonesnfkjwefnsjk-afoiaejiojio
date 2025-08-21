//GPT-4o-mini DATASET v1.0 Category: Bingo Simulator ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

#define SIZE 5
#define MAX_NUM 75

void initializeBingoCard(int card[SIZE][SIZE]) {
    int nums[MAX_NUM] = {0};
    int numCount = 0;

    for (int col = 0; col < SIZE; col++) {
        int start = col * 15 + 1; // B, I, N, G, O
        int end = start + 15;
        for (int row = 0; row < SIZE; row++) {
            int randNum;
            do {
                randNum = (rand() % (end - start)) + start;
            } while (nums[randNum] != 0);

            nums[randNum] = 1;
            card[row][col] = randNum;
        }
    }
    card[2][2] = 0; // Free space for the center
}

void printBingoCard(int card[SIZE][SIZE]) {
    printf(" B   I   N   G   O\n");
    printf("---------------------\n");
    for (int row = 0; row < SIZE; row++) {
        for (int col = 0; col < SIZE; col++) {
            if (card[row][col] == 0)
                printf(" *  ");
            else
                printf("%d   ", card[row][col]);
        }
        printf("\n");
    }
    printf("---------------------\n");
}

bool checkBingo(int card[SIZE][SIZE]) {
    // Check rows and columns
    for (int i = 0; i < SIZE; i++) {
        bool rowBingo = true;
        bool colBingo = true;
        for (int j = 0; j < SIZE; j++) {
            if (card[i][j] != 0) rowBingo = false;
            if (card[j][i] != 0) colBingo = false;
        }
        if (rowBingo || colBingo) return true;
    }

    // Check diagonals
    bool diag1Bingo = true;
    bool diag2Bingo = true;
    for (int i = 0; i < SIZE; i++) {
        if (card[i][i] != 0) diag1Bingo = false;
        if (card[i][SIZE - 1 - i] != 0) diag2Bingo = false;
    }

    return diag1Bingo || diag2Bingo;
}

void markNumber(int card[SIZE][SIZE], int number) {
    for (int row = 0; row < SIZE; row++) {
        for (int col = 0; col < SIZE; col++) {
            if (card[row][col] == number) {
                card[row][col] = 0; // Mark the number as called
                return;
            }
        }
    }
}

void callNumber(int *calledNumbers, int *callCount) {
    int number;
    do {
        number = rand() % MAX_NUM + 1;
    } while (calledNumbers[number] == 1);  // Ensure no duplicate calls

    calledNumbers[number] = 1;
    (*callCount)++;
    printf("Called Number: %d\n", number);
}

int main() {
    srand(time(NULL));
    int bingoCard[SIZE][SIZE];
    int calledNumbers[MAX_NUM + 1] = {0};
    int callCount = 0;

    initializeBingoCard(bingoCard);
    
    printf("Your Bingo Card:\n");
    printBingoCard(bingoCard);
    
    while (true) {
        callNumber(calledNumbers, &callCount);
        markNumber(bingoCard, calledNumbers[callCount]);
        
        printf("Current Bingo Card:\n");
        printBingoCard(bingoCard);
        
        if (checkBingo(bingoCard)) {
            printf("Bingo! You've won the game!\n");
            break;
        }
        printf("Press Enter to continue to the next call...\n");
        getchar();
    }

    return 0;
}