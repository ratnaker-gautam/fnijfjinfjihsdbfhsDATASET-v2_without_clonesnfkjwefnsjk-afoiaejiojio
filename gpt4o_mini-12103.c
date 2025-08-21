//GPT-4o-mini DATASET v1.0 Category: Bingo Simulator ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

#define BINGO_SIZE 5
#define RANGE 75

void initializeCard(int card[BINGO_SIZE][BINGO_SIZE]) {
    int nums[RANGE] = {0}; // Used to track if a number has already been chosen
    for (int col = 0; col < BINGO_SIZE; col++) {
        int start = col * 15 + 1; // Depending on the column
        int end = start + 15;

        for (int row = 0; row < BINGO_SIZE; row++) {
            int num;
            do {
                num = rand() % (end - start) + start;
            } while (nums[num - 1] != 0); // Keep generating until a new number is found
            nums[num - 1] = 1; // Mark this number as used
            card[row][col] = num;
        }
    }
    card[2][2] = 0;  // Free space in the middle of the Bingo card
}

void printCard(int card[BINGO_SIZE][BINGO_SIZE]) {
    printf("\nB   I   N   G   O\n");
    for (int row = 0; row < BINGO_SIZE; row++) {
        for (int col = 0; col < BINGO_SIZE; col++) {
            if (card[row][col] == 0)
                printf(" *  ");
            else
                printf("%-3d ", card[row][col]);
        }
        printf("\n");
    }
}

bool checkBingo(int card[BINGO_SIZE][BINGO_SIZE]) {
    // Check rows for bingo
    for (int row = 0; row < BINGO_SIZE; row++) {
        bool rowBingo = true;
        for (int col = 0; col < BINGO_SIZE; col++) {
            if (card[row][col] != 0) {
                rowBingo = false;
                break;
            }
        }
        if (rowBingo) return true;
    }

    // Check columns for bingo
    for (int col = 0; col < BINGO_SIZE; col++) {
        bool colBingo = true;
        for (int row = 0; row < BINGO_SIZE; row++) {
            if (card[row][col] != 0) {
                colBingo = false;
                break;
            }
        }
        if (colBingo) return true;
    }

    // Check diagonals for bingo
    bool diagBingo1 = true, diagBingo2 = true;
    for (int i = 0; i < BINGO_SIZE; i++) {
        if (card[i][i] != 0) diagBingo1 = false;
        if (card[i][BINGO_SIZE - 1 - i] != 0) diagBingo2 = false;
    }
    return diagBingo1 || diagBingo2;
}

void markNumber(int card[BINGO_SIZE][BINGO_SIZE], int number) {
    for (int row = 0; row < BINGO_SIZE; row++) {
        for (int col = 0; col < BINGO_SIZE; col++) {
            if (card[row][col] == number) {
                card[row][col] = 0; // Mark the number as chosen
            }
        }
    }
}

int main() {
    srand(time(NULL));
    int card[BINGO_SIZE][BINGO_SIZE];
    int calledNumbers[RANGE] = {0};
    
    initializeCard(card);
    printCard(card);

    while (true) {
        printf("\nPress Enter to call a new number... ");
        getchar();

        int number;
        do {
            number = rand() % RANGE + 1; // Random number from 1 to 75
        } while (calledNumbers[number - 1] != 0);
        
        calledNumbers[number - 1] = 1; // Mark this number as called
        printf("Number called: %d\n", number);

        markNumber(card, number);
        printCard(card);

        if (checkBingo(card)) {
            printf("Bingo! You've won!\n");
            break;
        }
    }

    return 0;
}