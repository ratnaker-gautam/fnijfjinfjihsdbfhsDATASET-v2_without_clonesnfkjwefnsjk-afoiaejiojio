//GPT-4o-mini DATASET v1.0 Category: Bingo Simulator ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 5
#define MAX_NUM 75

// Function to initialize the Bingo card
void initCard(int card[SIZE][SIZE]) {
    int col, num, i;
    
    for (col = 0; col < SIZE; col++) {
        int start = col * 15 + 1;
        int end = start + 14;
        int count = 0;

        while (count < SIZE) {
            num = (rand() % (end - start + 1)) + start;

            // Check for duplicates
            int duplicate = 0;
            for (i = 0; i < SIZE; i++) {
                if (card[i][col] == num) {
                    duplicate = 1;
                    break;
                }
            }

            // If no duplicates, place the number in the card
            if (!duplicate) {
                card[count][col] = num;
                count++;
            }
        }
    }

    // Set the center space as a free space
    card[SIZE / 2][SIZE / 2] = 0;
}

// Function to print the Bingo card
void printCard(int card[SIZE][SIZE]) {
    printf("B   I   N   G   O\n");
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (card[i][j] == 0) {
                printf(" * "); // Free space
            } else {
                printf("%-3d ", card[i][j]);
            }
        }
        printf("\n");
    }
}

// Function to draw a random number
int drawNumber(int drawnNumbers[]) {
    int num;
    int unique = 0;
    
    while (!unique) {
        num = rand() % MAX_NUM + 1;
        if (!drawnNumbers[num-1]) {
            drawnNumbers[num-1] = 1;
            unique = 1;
        }
    }
    
    return num;
}

// Function to check if there is a Bingo
int checkBingo(int card[SIZE][SIZE]) {
    int row, col;

    // Check rows and columns
    for (row = 0; row < SIZE; row++) {
        if ((card[row][0] == -1) && (card[row][1] == -1) &&
            (card[row][2] == -1) && (card[row][3] == -1) &&
            (card[row][4] == -1)) {
            return 1; // Bingo found in a row
        }
    }

    for (col = 0; col < SIZE; col++) {
        if ((card[0][col] == -1) && (card[1][col] == -1) &&
            (card[2][col] == -1) && (card[3][col] == -1) &&
            (card[4][col] == -1)) {
            return 1; // Bingo found in a column
        }
    }

    // Check diagonals
    if ((card[0][0] == -1) && (card[1][1] == -1) &&
        (card[2][2] == -1) && (card[3][3] == -1) &&
        (card[4][4] == -1)) {
        return 1; // Bingo found in a diagonal
    }
    
    if ((card[0][4] == -1) && (card[1][3] == -1) &&
        (card[2][2] == -1) && (card[3][1] == -1) &&
        (card[4][0] == -1)) {
        return 1; // Bingo found in the other diagonal
    }

    return 0; // No Bingo found
}

// Function to mark the drawn number on the card
void markNumber(int card[SIZE][SIZE], int number) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (card[i][j] == number) {
                card[i][j] = -1; // Marking the number as found
            }
        }
    }
}

int main() {
    srand(time(0)); // Seed for random number generation
    int card[SIZE][SIZE];
    int drawnNumbers[MAX_NUM] = {0};
    int isBingo = 0;
    
    // Initialize and print the Bingo card
    initCard(card);
    printCard(card);

    printf("\nStarting the Bingo game...\n");
    
    // Game loop
    while (!isBingo) {
        int number = drawNumber(drawnNumbers);
        printf("Drawn number: %d\n", number);
        markNumber(card, number);
        printCard(card);
        isBingo = checkBingo(card);
        if (isBingo) {
            printf("BINGO! You've won!\n");
        }
        getchar(); // Wait for user input before the next draw
    }

    return 0;
}