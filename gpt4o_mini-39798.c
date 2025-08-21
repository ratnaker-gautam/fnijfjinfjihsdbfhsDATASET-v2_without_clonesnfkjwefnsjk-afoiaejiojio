//GPT-4o-mini DATASET v1.0 Category: Bingo Simulator ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

#define BINGO_SIZE 5
#define MAX_NUM 75

void initializeBingoCard(int card[BINGO_SIZE][BINGO_SIZE]);
void printBingoCard(int card[BINGO_SIZE][BINGO_SIZE]);
void callNumbers(int *calledNumbers, int *lastCalled);
bool checkWin(int card[BINGO_SIZE][BINGO_SIZE], int *calledNumbers);
void markCard(int card[BINGO_SIZE][BINGO_SIZE], int *calledNumbers);
void drawGame();
void displayInstructions();

int main() {
    srand(time(NULL)); 
    drawGame();
    return 0;
}

void drawGame() {
    int bingoCard[BINGO_SIZE][BINGO_SIZE];
    initializeBingoCard(bingoCard);
    
    int calledNumbers[MAX_NUM + 1] = {0};
    int lastCalled = 0;
    
    printf("Welcome to the Bingo Game!\n");
    displayInstructions();
    printBingoCard(bingoCard);
    
    while (true) {
        callNumbers(calledNumbers, &lastCalled);
        markCard(bingoCard, calledNumbers);
        
        printf("\nCalled Numbers: ");
        for (int i = 1; i <= MAX_NUM; i++) {
            if (calledNumbers[i]) {
                printf("%d ", i);
            }
        }
        printf("\n");
        
        if (checkWin(bingoCard, calledNumbers)) {
            printf("\nBINGO! You win!\n");
            break;
        }
        printf("\nPress Enter to call the next number...");
        getchar();
    }
}

void initializeBingoCard(int card[BINGO_SIZE][BINGO_SIZE]) {
    int colLimits[5][2] = {{1, 15}, {16, 30}, {31, 45}, {46, 60}, {61, 75}};
    bool numExists[MAX_NUM + 1] = {false};
    
    for (int col = 0; col < BINGO_SIZE; col++) {
        int min = colLimits[col][0];
        int max = colLimits[col][1];
        for (int row = 0; row < BINGO_SIZE; row++) {
            int num;
            do {
                num = rand() % (max - min + 1) + min;
            } while (numExists[num]);
            numExists[num] = true;
            card[row][col] = num;
        }
    }
    card[2][2] = 0;  // Free space in the center
}

void printBingoCard(int card[BINGO_SIZE][BINGO_SIZE]) {
    printf("\nYour Bingo Card:\n");
    printf(" B   I   N   G   O\n");
    for (int row = 0; row < BINGO_SIZE; row++) {
        for (int col = 0; col < BINGO_SIZE; col++) {
            if (card[row][col] == 0) {  
                printf(" *  ");
            } else {
                printf("%-3d ", card[row][col]);
            }
        }
        printf("\n");
    }
}

void callNumbers(int *calledNumbers, int *lastCalled) {
    int num;
    do {
        num = rand() % MAX_NUM + 1;
    } while (calledNumbers[num]);
    
    calledNumbers[num] = 1;
    *lastCalled = num;
    printf("The number called is: %d\n", num);
}

bool checkWin(int card[BINGO_SIZE][BINGO_SIZE], int *calledNumbers) {
    for (int row = 0; row < BINGO_SIZE; row++) {
        bool rowWin = true;
        for (int col = 0; col < BINGO_SIZE; col++) {
            if (card[row][col] != 0 && !calledNumbers[card[row][col]]) {
                rowWin = false;
                break;
            }
        }
        if (rowWin) return true;
    }
    
    for (int col = 0; col < BINGO_SIZE; col++) {
        bool colWin = true;
        for (int row = 0; row < BINGO_SIZE; row++) {
            if (card[row][col] != 0 && !calledNumbers[card[row][col]]) {
                colWin = false;
                break;
            }
        }
        if (colWin) return true;
    }
    
    bool diagWin1 = true;
    bool diagWin2 = true;
    for (int i = 0; i < BINGO_SIZE; i++) {
        if (card[i][i] != 0 && !calledNumbers[card[i][i]]) {
            diagWin1 = false;
        }
        if (card[i][BINGO_SIZE - 1 - i] != 0 && !calledNumbers[card[i][BINGO_SIZE - 1 - i]]) {
            diagWin2 = false;
        }
    }
    return diagWin1 || diagWin2;
}

void markCard(int card[BINGO_SIZE][BINGO_SIZE], int *calledNumbers) {
    for (int row = 0; row < BINGO_SIZE; row++) {
        for (int col = 0; col < BINGO_SIZE; col++) {
            if (card[row][col] != 0 && calledNumbers[card[row][col]]) {
                card[row][col] = 0;  // Marking the number as called
            }
        }
    }
}

void displayInstructions() {
    printf("Instructions:\n");
    printf("1. Press Enter after each called number to proceed.\n");
    printf("2. Mark your Bingo card and aim to complete a row, column, or diagonal!\n");
    printf("3. Enjoy playing Bingo!\n\n");
}