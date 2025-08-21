//GPT-4o-mini DATASET v1.0 Category: Bingo Simulator ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BINGO_SIZE 5
#define MAX_NUMBER 75

// Function to initialize the Bingo card
void initializeCard(int card[BINGO_SIZE][BINGO_SIZE]) {
    int col_ranges[5][2] = {{1, 15}, {16, 30}, {31, 45}, {46, 60}, {61, 75}};
    for (int i = 0; i < BINGO_SIZE; i++) {
        int numbers[BINGO_SIZE] = {0};
        // Fill each column with unique numbers
        for (int j = 0; j < BINGO_SIZE; j++) {
            int random_number;
            int unique;
            do {
                unique = 1;
                random_number = rand() % (col_ranges[i][1] - col_ranges[i][0] + 1) + col_ranges[i][0];
                for (int k = 0; k < j; k++) {
                    if (numbers[k] == random_number) {
                        unique = 0;
                        break;
                    }
                }
            } while (!unique);
            numbers[j] = random_number;
        }
        // Assign numbers to the card
        for (int j = 0; j < BINGO_SIZE; j++) {
            card[j][i] = numbers[j];
        }
    }
    // Set the center space to free
    card[2][2] = 0; // 0 represents a free space
}

// Function to print the Bingo card
void printCard(int card[BINGO_SIZE][BINGO_SIZE]) {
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
}

// Function to draw a random number
int drawNumber(int drawn_numbers[]) {
    int number;
    int unique;
    do {
        unique = 1;
        number = rand() % MAX_NUMBER + 1;
        for (int i = 0; i < MAX_NUMBER; i++) {
            if (drawn_numbers[i] == number) {
                unique = 0;
                break;
            }
        }
    } while (!unique);
    return number;
}

// Function to mark the Bingo card
void markCard(int card[BINGO_SIZE][BINGO_SIZE], int number) {
    for (int i = 0; i < BINGO_SIZE; i++) {
        for (int j = 0; j < BINGO_SIZE; j++) {
            if (card[i][j] == number) {
                card[i][j] = 0; // Mark number as 0
            }
        }
    }
}

// Function to check for bingo win
int checkBingo(int card[BINGO_SIZE][BINGO_SIZE]) {
    // Check rows and columns
    for (int i = 0; i < BINGO_SIZE; i++) {
        int row_bingo = 1;
        int col_bingo = 1;
        for (int j = 0; j < BINGO_SIZE; j++) {
            if (card[i][j] != 0) row_bingo = 0;
            if (card[j][i] != 0) col_bingo = 0;
        }
        if (row_bingo || col_bingo) return 1; // Bingo found
    }
    // Check diagonals
    int diag1 = 1, diag2 = 1;
    for (int i = 0; i < BINGO_SIZE; i++) {
        if (card[i][i] != 0) diag1 = 0;
        if (card[i][BINGO_SIZE - 1 - i] != 0) diag2 = 0;
    }
    return diag1 || diag2;
}

int main() {
    int card[BINGO_SIZE][BINGO_SIZE];
    int drawn_numbers[MAX_NUMBER] = {0};
    srand(time(NULL)); // Seed random number generator

    printf("Welcome to Bingo Simulator!\n");
    initializeCard(card);
    printCard(card);

    int bingo_found = 0;
    
    while (!bingo_found) {
        int number = drawNumber(drawn_numbers);
        drawn_numbers[number - 1] = number;
        printf("Drawn number: %d\n", number);
        markCard(card, number);
        printCard(card);
        bingo_found = checkBingo(card);
        
        if (bingo_found) {
            printf("Bingo! You win!\n");
            break;
        }
    }
    
    return 0;
}