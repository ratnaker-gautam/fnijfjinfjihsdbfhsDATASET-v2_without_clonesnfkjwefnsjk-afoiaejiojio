//GPT-4o-mini DATASET v1.0 Category: Bingo Simulator ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

#define BINGO_SIZE 5
#define NUMBERS_COUNT 75

void initializeCard(int card[BINGO_SIZE][BINGO_SIZE]) {
    int numbers[NUMBERS_COUNT] = {0};
    
    // Fill the bingo card
    for (int i = 0; i < BINGO_SIZE; i++) {
        int colStart = i * (NUMBERS_COUNT / BINGO_SIZE) + 1; 
        int colEnd = (i + 1) * (NUMBERS_COUNT / BINGO_SIZE);
        int count = 0;
        
        while (count < BINGO_SIZE) {
            int num = rand() % (colEnd - colStart + 1) + colStart;

            // Check for duplicates
            bool isDuplicate = false;
            for (int j = 0; j < count; j++) {
                if (numbers[j] == num) {
                    isDuplicate = true;
                    break;
                }
            }
            if (!isDuplicate) {
                numbers[count++] = num;
                card[count - 1][i] = num; 
            }
        }
    }
    card[2][2] = 0; // Free space in the center
}

void printCard(int card[BINGO_SIZE][BINGO_SIZE]) {
    printf("\n");
    printf(" B   I   N   G   O\n");
    
    for (int i = 0; i < BINGO_SIZE; i++) {
        for (int j = 0; j < BINGO_SIZE; j++) {
            if (card[i][j] == 0) {
                printf(" *  ");
            } else {
                printf("%2d  ", card[i][j]);
            }
        }
        printf("\n");
    }
    printf("\n");
}

bool checkBingo(int card[BINGO_SIZE][BINGO_SIZE]) {
    // Check rows and columns
    for (int i = 0; i < BINGO_SIZE; i++) {
        if (card[i][0] == 0 && card[i][1] == 0 && card[i][2] == 0 && card[i][3] == 0 && card[i][4] == 0) {
            return true; // Row bingo
        }
        if (card[0][i] == 0 && card[1][i] == 0 && card[2][i] == 0 && card[3][i] == 0 && card[4][i] == 0) {
            return true; // Column bingo
        }
    }
    
    // Check diagonals
    if (card[0][0] == 0 && card[1][1] == 0 && card[2][2] == 0 && card[3][3] == 0 && card[4][4] == 0) {
        return true; // Diagonal bingo
    }
    if (card[0][4] == 0 && card[1][3] == 0 && card[2][2] == 0 && card[3][1] == 0 && card[4][0] == 0) {
        return true; // Other diagonal bingo
    }
    
    return false;
}

void markNumber(int card[BINGO_SIZE][BINGO_SIZE], int number) {
    for (int i = 0; i < BINGO_SIZE; i++) {
        for (int j = 0; j < BINGO_SIZE; j++) {
            if (card[i][j] == number) {
                card[i][j] = 0; // Mark the number
                return; 
            }
        }
    }
}

int main() {
    srand(time(NULL));
    
    int bingoCard[BINGO_SIZE][BINGO_SIZE] = {0};
    initializeCard(bingoCard);
    
    // Display the bingo card
    printCard(bingoCard);
    
    int drawnNumbers[NUMBERS_COUNT] = {0};
    int drawnCount = 0;
    bool gameOngoing = true;
    
    while (gameOngoing) {
        int number = rand() % NUMBERS_COUNT + 1;
        
        // Check if the number has already been drawn
        if (drawnCount > 0) {
            for (int i = 0; i < drawnCount; i++) {
                if (drawnNumbers[i] == number) {
                    number = -1; // repeat drawn number
                    break;
                }
            }
        }

        // If number is unique, draw it
        if (number != -1) {
            drawnNumbers[drawnCount++] = number;
            printf("Number drawn: %d\n", number);
            markNumber(bingoCard, number);
            printCard(bingoCard);
            
            if (checkBingo(bingoCard)) {
                printf("BINGO! You've won!\n");
                gameOngoing = false;
            }
        }
    }

    printf("Thank you for playing!\n");
    return 0;
}