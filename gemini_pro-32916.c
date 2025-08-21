//GEMINI-pro DATASET v1.0 Category: Bingo Simulator ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Bingo card dimensions
#define ROWS 5
#define COLS 5

// Bingo card
int card[ROWS][COLS];

// Function to generate a random bingo card
void generate_card() {
    // Seed the random number generator
    srand(time(NULL));

    // Generate a random number for each cell in the card
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            card[i][j] = rand() % 90 + 1;
        }
    }
}

// Function to print the bingo card
void print_card() {
    // Print the top border of the card
    printf("╔═══╤═══╤═══╤═══╤═══╗\n");

    // Print each row of the card
    for (int i = 0; i < ROWS; i++) {
        printf("║ ");
        for (int j = 0; j < COLS; j++) {
            printf("%2d ", card[i][j]);
        }
        printf("║\n");
    }

    // Print the bottom border of the card
    printf("╚═══╧═══╧═══╧═══╧═══╝\n");
}

// Function to check if a number is on the bingo card
int check_number(int number) {
    // Loop through each cell in the card
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            // If the number is found, return its position
            if (card[i][j] == number) {
                return 1;
            }
        }
    }

    // If the number is not found, return 0
    return 0;
}

// Function to check if there is a winner
int check_winner() {
    // Check each row for a winner
    for (int i = 0; i < ROWS; i++) {
        int count = 0;
        for (int j = 0; j < COLS; j++) {
            if (card[i][j] == 0) {
                count++;
            }
        }
        if (count == COLS) {
            return 1;
        }
    }

    // Check each column for a winner
    for (int j = 0; j < COLS; j++) {
        int count = 0;
        for (int i = 0; i < ROWS; i++) {
            if (card[i][j] == 0) {
                count++;
            }
        }
        if (count == ROWS) {
            return 1;
        }
    }

    // Check the diagonals for a winner
    int count1 = 0;
    for (int i = 0; i < ROWS; i++) {
        if (card[i][i] == 0) {
            count1++;
        }
    }
    if (count1 == ROWS) {
        return 1;
    }

    int count2 = 0;
    for (int i = 0; i < ROWS; i++) {
        if (card[i][ROWS - 1 - i] == 0) {
            count2++;
        }
    }
    if (count2 == ROWS) {
        return 1;
    }

    // No winner yet
    return 0;
}

// Main function
int main() {
    // Generate a bingo card
    generate_card();

    // Print the bingo card
    printf("Your bingo card:\n");
    print_card();

    // Play the game
    int number;
    while (!check_winner()) {
        // Get a random number
        number = rand() % 90 + 1;

        // Check if the number is on the card
        if (check_number(number)) {
            // Mark the number as called
            for (int i = 0; i < ROWS; i++) {
                for (int j = 0; j < COLS; j++) {
                    if (card[i][j] == number) {
                        card[i][j] = 0;
                    }
                }
            }

            // Print the updated card
            printf("Number %d called:\n", number);
            print_card();
        }
    }

    // Announce the winner
    printf("Congratulations! You won!\n");

    return 0;
}