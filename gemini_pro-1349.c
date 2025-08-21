//GEMINI-pro DATASET v1.0 Category: Bingo Simulator ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Bingo card dimensions
#define ROWS 5
#define COLS 5

// Bingo card
int card[ROWS][COLS];

// Generate a random number between min and max (inclusive)
int rand_range(int min, int max) {
    return rand() % (max - min + 1) + min;
}

// Generate a random Bingo card
void generate_card() {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            // Generate a random number between 1 and 75
            int num = rand_range(1, 75);

            // Make sure the number isn't already on the card
            while (card[i][j] == num) {
                num = rand_range(1, 75);
            }

            // Add the number to the card
            card[i][j] = num;
        }
    }
}

// Print the Bingo card
void print_card() {
    printf("Your Bingo card:\n");
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            printf("%2d ", card[i][j]);
        }
        printf("\n");
    }
}

// Check if a number is on the Bingo card
int check_number(int num) {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            if (card[i][j] == num) {
                return 1;
            }
        }
    }
    return 0;
}

// Check if the player has won Bingo
int check_win() {
    // Check for horizontal wins
    for (int i = 0; i < ROWS; i++) {
        int count = 0;
        for (int j = 0; j < COLS; j++) {
            if (card[i][j] == -1) {
                count++;
            }
        }
        if (count == COLS) {
            return 1;
        }
    }

    // Check for vertical wins
    for (int j = 0; j < COLS; j++) {
        int count = 0;
        for (int i = 0; i < ROWS; i++) {
            if (card[i][j] == -1) {
                count++;
            }
        }
        if (count == ROWS) {
            return 1;
        }
    }

    // Check for diagonal wins
    int count1 = 0;
    for (int i = 0; i < ROWS; i++) {
        if (card[i][i] == -1) {
            count1++;
        }
    }
    if (count1 == ROWS) {
        return 1;
    }

    int count2 = 0;
    for (int i = 0; i < ROWS; i++) {
        if (card[i][ROWS - 1 - i] == -1) {
            count2++;
        }
    }
    if (count2 == ROWS) {
        return 1;
    }

    // No wins yet
    return 0;
}

// Play Bingo!
void play_bingo() {
    // Generate a random Bingo card
    generate_card();

    // Print the Bingo card
    print_card();

    // Loop until the player wins or runs out of numbers
    while (1) {
        // Get a random number
        int num = rand_range(1, 75);

        // Check if the number is on the Bingo card
        if (check_number(num)) {
            // Mark the number as called
            for (int i = 0; i < ROWS; i++) {
                for (int j = 0; j < COLS; j++) {
                    if (card[i][j] == num) {
                        card[i][j] = -1;
                    }
                }
            }

            // Check if the player has won
            if (check_win()) {
                printf("You won!\n");
                break;
            }
        } else {
            // The number is not on the Bingo card
            printf("No match! The number %d was called.\n", num);
        }
    }
}

int main() {
    // Seed the random number generator
    srand(time(NULL));

    // Play Bingo!
    play_bingo();

    return 0;
}