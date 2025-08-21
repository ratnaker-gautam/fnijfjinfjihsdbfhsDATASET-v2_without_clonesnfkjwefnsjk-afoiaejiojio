//GEMINI-pro DATASET v1.0 Category: Bingo Simulator ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Bingo card dimensions
#define ROWS 5
#define COLS 5

// Function to generate a random number between min and max inclusive
int rand_range(int min, int max) {
    return rand() % (max - min + 1) + min;
}

// Function to print the bingo card
void print_card(int card[][COLS]) {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            printf("%2d ", card[i][j]);
        }
        printf("\n");
    }
}

// Function to check if the card has won
int check_win(int card[][COLS], int called_numbers[]) {
    // Check rows
    for (int i = 0; i < ROWS; i++) {
        int count = 0;
        for (int j = 0; j < COLS; j++) {
            if (card[i][j] == called_numbers[j]) {
                count++;
            }
        }
        if (count == COLS) {
            return 1;
        }
    }

    // Check columns
    for (int i = 0; i < COLS; i++) {
        int count = 0;
        for (int j = 0; j < ROWS; j++) {
            if (card[j][i] == called_numbers[j]) {
                count++;
            }
        }
        if (count == ROWS) {
            return 1;
        }
    }

    // Check diagonals
    int count1 = 0;
    for (int i = 0; i < ROWS; i++) {
        if (card[i][i] == called_numbers[i]) {
            count1++;
        }
    }
    if (count1 == ROWS) {
        return 1;
    }

    int count2 = 0;
    for (int i = 0; i < ROWS; i++) {
        if (card[i][ROWS - i - 1] == called_numbers[i]) {
            count2++;
        }
    }
    if (count2 == ROWS) {
        return 1;
    }

    return 0;
}

// Main function
int main() {
    // Seed the random number generator
    srand(time(NULL));

    // Create the bingo card
    int card[ROWS][COLS];
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            card[i][j] = rand_range(1, 75);
        }
    }

    // Print the bingo card
    printf("Your bingo card:\n");
    print_card(card);

    // Generate the called numbers
    int called_numbers[75];
    for (int i = 0; i < 75; i++) {
        called_numbers[i] = rand_range(1, 75);
    }

    // Play the game
    int turn = 0;
    while (turn < 75) {
        // Print the current turn
        printf("Turn %d: %d\n", turn + 1, called_numbers[turn]);

        // Check if the card has won
        if (check_win(card, called_numbers)) {
            printf("Bingo! You won!\n");
            break;
        }

        turn++;
    }

    // If the card did not win, print a message
    if (turn == 75) {
        printf("Sorry, you did not win this game.\n");
    }

    return 0;
}