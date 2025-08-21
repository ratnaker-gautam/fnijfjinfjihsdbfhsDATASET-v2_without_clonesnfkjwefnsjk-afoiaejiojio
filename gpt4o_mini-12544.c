//GPT-4o-mini DATASET v1.0 Category: Bingo Simulator ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 5 // Define the size of the Bingo card
#define MAX_NUM 75 // Maximum number range for Bingo

void initializeCard(int card[SIZE][SIZE]) {
    // This function initializes the Bingo card with random numbers
    int numbers[MAX_NUM] = {0};  // Array to keep track of used numbers
    int count = 0;

    srand(time(NULL)); // Seed the random number generator

    for (int col = 0; col < SIZE; col++) {
        int col_min = col * 15 + 1; // Minimum number for current column
        int col_max = col_min + 14;  // Maximum number for current column
        int num_count = 0;

        while (num_count < SIZE) { // Fill the column with unique random numbers
            int num = rand() % (col_max - col_min + 1) + col_min;

            if (numbers[num - 1] == 0) { // Check if the number is unique
                numbers[num - 1] = 1; // Mark number as used
                card[num_count][col] = num; // Fill the Bingo card
                num_count++;
            }
        }
    }
    card[2][2] = 0; // Free space in the center
}

void printCard(int card[SIZE][SIZE]) {
    // This function prints the Bingo card 
    const char *header[] = {" B ", " I ", " N ", " G ", " O "};
    printf("\n");

    for (int i = 0; i < SIZE; i++) {
        if (i == 0) {
            for (int j = 0; j < SIZE; j++) {
                printf("%s ", header[j]);
            }
            printf("\n");
        }
        for (int j = 0; j < SIZE; j++) {
            if (card[i][j] == 0) {
                printf(" * "); // Free space representation
            } else {
                printf("%2d ", card[i][j]);
            }
        }
        printf("\n");
    }
}

void markNumber(int card[SIZE][SIZE], int number) {
    // Function to mark the drawn number on the Bingo card
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (card[i][j] == number) {
                card[i][j] = 0; // Mark number as found (0 indicates marked)
            }
        }
    }
}

int checkWin(int card[SIZE][SIZE]) {
    // Function to check if there's a winner
    // Check rows
    for (int i = 0; i < SIZE; i++) {
        int win = 1;
        for (int j = 0; j < SIZE; j++) {
            if (card[i][j] != 0) {
                win = 0;
                break;
            }
        }
        if (win) return 1; // Win found in a row
    }

    // Check columns
    for (int j = 0; j < SIZE; j++) {
        int win = 1;
        for (int i = 0; i < SIZE; i++) {
            if (card[i][j] != 0) {
                win = 0;
                break;
            }
        }
        if (win) return 1; // Win found in a column
    }

    // Check diagonals
    if (card[0][0] == 0 && card[1][1] == 0 && card[2][2] == 0 && card[3][3] == 0 && card[4][4] == 0) {
        return 1; // Win in main diagonal
    }
    if (card[0][4] == 0 && card[1][3] == 0 && card[2][2] == 0 && card[3][1] == 0 && card[4][0] == 0) {
        return 1; // Win in anti-diagonal
    }

    return 0; // No winner
}

int main() {
    int card[SIZE][SIZE] = {0};
    int number, drawn_numbers[MAX_NUM] = {0};
    int win = 0;

    initializeCard(card);
    printCard(card);

    printf("\nStarting the Bingo game!\n");

    for (int rounds = 0; rounds < MAX_NUM; rounds++) {
        // Draw a random number
        while (1) {
            number = rand() % MAX_NUM + 1;
            if (drawn_numbers[number - 1] == 0) {
                drawn_numbers[number - 1] = 1; // Mark number as drawn
                break;
            }
        }

        printf("Drawn number: %d\n", number);
        markNumber(card, number);
        printCard(card);
        
        if (checkWin(card)) {
            printf("Bingo! You have won!\n");
            win = 1;
            break;
        }
    }

    if (!win) {
        printf("No more numbers left to draw. Better luck next time!\n");
    }

    return 0;
}