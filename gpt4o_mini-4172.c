//GPT-4o-mini DATASET v1.0 Category: Bingo Simulator ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>
#include <stdbool.h>

#define SIZE 5 // Bingo Card Size
#define MAX_NUM 75 // Maximum number for Bingo

void initializeCard(int card[SIZE][SIZE]) {
    int nums[MAX_NUM] = {0};
    int num;

    for (int col = 0; col < SIZE; col++) {
        int start = col * 15 + 1;
        int end = start + 14;

        for (int row = 0; row < SIZE; row++) {
            bool unique;
            do {
                unique = true;
                num = rand() % (end - start + 1) + start;

                if (nums[num-1] == 1) {
                    unique = false; // Already used this number
                }
            } while (!unique);

            card[row][col] = num;
            nums[num-1] = 1; // Mark number as used
        }
    }
    
    card[SIZE/2][SIZE/2] = 0; // Free space in the center
}

void printCard(int card[SIZE][SIZE]) {
    printf("Your Bingo Card:\n");
    for (int row = 0; row < SIZE; row++) {
        for (int col = 0; col < SIZE; col++) {
            if (card[row][col] == 0) {
                printf(" *  ");
            } else {
                printf("%2d  ", card[row][col]);
            }
        }
        printf("\n");
    }
}

void markNumber(int card[SIZE][SIZE], int number) {
    for (int row = 0; row < SIZE; row++) {
        for (int col = 0; col < SIZE; col++) {
            if (card[row][col] == number) {
                card[row][col] = 0; // Marked
                return;
            }
        }
    }
}

bool checkBingo(int card[SIZE][SIZE]) {
    // Check rows and columns
    for (int i = 0; i < SIZE; i++) {
        bool rowBingo = true, colBingo = true;
        for (int j = 0; j < SIZE; j++) {
            if (card[i][j] != 0) rowBingo = false;
            if (card[j][i] != 0) colBingo = false;
        }
        if (rowBingo || colBingo) return true;
    }

    // Check diagonals
    bool diag1Bingo = true, diag2Bingo = true;
    for (int i = 0; i < SIZE; i++) {
        if (card[i][i] != 0) diag1Bingo = false;
        if (card[i][SIZE-i-1] != 0) diag2Bingo = false;
    }

    return diag1Bingo || diag2Bingo;
}

int main() {
    int card[SIZE][SIZE] = {0};
    bool gameRunning = true;
    int drawnNumbers[MAX_NUM] = {0};
    int numberOfDraws = 0;

    srand(time(NULL)); // Seed for randomness

    initializeCard(card);
    printCard(card);

    printf("Bingo game has started! Hold your breath...\n");

    while (gameRunning) {
        int drawnNumber = 0;
        // Drawing a unique number
        do {
            drawnNumber = rand() % MAX_NUM + 1;
        } while (drawnNumbers[drawnNumber - 1]);

        drawnNumbers[drawnNumber - 1] = 1; // Marking drawn number
        numberOfDraws++;

        printf("Number drawn is: %d\n", drawnNumber);
        
        markNumber(card, drawnNumber);
        printCard(card);

        if (checkBingo(card)) {
            printf("Bingo! You got it after %d draws!\n", numberOfDraws);
            gameRunning = false; // End game
        }
        
        // Simulate paranoia – Suspicious delay after each draw
        sleep(2); // Wait for 2 seconds, too quiet...
        printf("Waiting... (Is someone watching?)\n");
    }

    printf("Game over! Better luck next time, or should you even play...?\n");
    return 0;
}