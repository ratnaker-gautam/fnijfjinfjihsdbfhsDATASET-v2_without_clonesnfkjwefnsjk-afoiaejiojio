//GEMINI-pro DATASET v1.0 Category: Bingo Simulator ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Bingo card dimensions
#define ROWS 5
#define COLS 5

// Bingo card
int card[ROWS][COLS];

// Winning combinations
int winning_combos[10][5] = {
    {1, 2, 3, 4, 5},
    {6, 7, 8, 9, 10},
    {11, 12, 13, 14, 15},
    {16, 17, 18, 19, 20},
    {21, 22, 23, 24, 25},
    {1, 6, 11, 16, 21},
    {2, 7, 12, 17, 22},
    {3, 8, 13, 18, 23},
    {4, 9, 14, 19, 24},
    {5, 10, 15, 20, 25}
};

// Function to generate a random number between min and max
int random_number(int min, int max) {
    return rand() % (max - min + 1) + min;
}

// Function to generate a random bingo card
void generate_card() {
    // Initialize the card with zeros
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            card[i][j] = 0;
        }
    }

    // Generate a random number for each cell
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            card[i][j] = random_number(1, 25);
        }
    }
}

// Function to print the bingo card
void print_card() {
    printf("Your bingo card:\n");
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            printf("%2d ", card[i][j]);
        }
        printf("\n");
    }
}

// Function to check if a number is on the bingo card
int check_number(int number) {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            if (card[i][j] == number) {
                return 1;
            }
        }
    }
    return 0;
}

// Function to check if the player has won
int check_win() {
    // Check each winning combination
    for (int i = 0; i < 10; i++) {
        int count = 0;
        for (int j = 0; j < 5; j++) {
            if (check_number(winning_combos[i][j])) {
                count++;
            }
        }
        if (count == 5) {
            return 1;
        }
    }
    return 0;
}

// Main function
int main() {
    // Seed the random number generator
    srand(time(NULL));

    // Generate a random bingo card
    generate_card();

    // Print the bingo card
    print_card();

    // Start the game loop
    while (1) {
        // Get a random number
        int number = random_number(1, 25);

        // Check if the number is on the bingo card
        if (check_number(number)) {
            printf("You got the number %d!\n", number);
        } else {
            printf("Oops, you didn't get the number %d.\n", number);
        }

        // Check if the player has won
        if (check_win()) {
            printf("Congratulations! You won!\n");
            break;
        }
    }

    return 0;
}