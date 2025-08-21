//GEMINI-pro DATASET v1.0 Category: Bingo Simulator ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the size of the bingo card
#define CARD_SIZE 5

// Define the number of rows and columns in the bingo card
#define ROWS 5
#define COLS 5

// Define the number of balls to draw
#define NUM_BALLS 75

// Define the bingo card
int card[CARD_SIZE][CARD_SIZE];

// Define the array of balls
int balls[NUM_BALLS];

// Define the current ball drawn
int current_ball;

// Function to generate a random number
int random_number(int min, int max) {
    return rand() % (max - min + 1) + min;
}

// Function to initialize the bingo card
void initialize_card() {
    // Loop through each row and column
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            // Generate a random number between 1 and 99
            int number = random_number(1, 99);

            // Check if the number is already on the card
            while (card[i][j] == number) {
                // If the number is already on the card, generate a new number
                number = random_number(1, 99);
            }

            // Set the number on the card
            card[i][j] = number;
        }
    }
}

// Function to print the bingo card
void print_card() {
    // Loop through each row and column
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            // Print the number on the card
            printf("%d  ", card[i][j]);
        }

        // Print a newline character
        printf("\n");
    }
}

// Function to draw a ball
void draw_ball() {
    // Generate a random number between 1 and 75
    current_ball = random_number(1, 75);

    // Print the ball that was drawn
    printf("Ball drawn: %d\n", current_ball);
}

// Function to check if a player has won
int check_win() {
    // Check if the player has a horizontal line
    for (int i = 0; i < ROWS; i++) {
        int count = 0;
        for (int j = 0; j < COLS; j++) {
            if (card[i][j] == current_ball) {
                count++;
            }
        }

        if (count == 5) {
            return 1;
        }
    }

    // Check if the player has a vertical line
    for (int i = 0; i < COLS; i++) {
        int count = 0;
        for (int j = 0; j < ROWS; j++) {
            if (card[j][i] == current_ball) {
                count++;
            }
        }

        if (count == 5) {
            return 1;
        }
    }

    // Check if the player has a diagonal line
    int count = 0;
    for (int i = 0; i < ROWS; i++) {
        if (card[i][i] == current_ball) {
            count++;
        }
    }

    if (count == 5) {
        return 1;
    }

    count = 0;
    for (int i = 0; i < ROWS; i++) {
        if (card[i][ROWS - 1 - i] == current_ball) {
            count++;
        }
    }

    if (count == 5) {
        return 1;
    }

    // The player has not won yet
    return 0;
}

// Function to play the game
void play_game() {
    // Initialize the bingo card
    initialize_card();

    // Print the bingo card
    print_card();

    // Draw balls until a player wins
    while (!check_win()) {
        // Draw a ball
        draw_ball();
    }

    // Print the winning message
    printf("You won!\n");
}

// Main function
int main() {
    // Seed the random number generator
    srand(time(NULL));

    // Play the game
    play_game();

    return 0;
}