//GEMINI-pro DATASET v1.0 Category: Bingo Simulator ; Style: single-threaded
// C Bingo Simulator

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Bingo card size
#define CARD_SIZE 5

// Number of balls to draw
#define BALLS_TO_DRAW 75

// Bingo card
int card[CARD_SIZE][CARD_SIZE];

// Balls drawn
int balls[BALLS_TO_DRAW];

// Marks whether a number has been drawn
int drawn[BALLS_TO_DRAW];

// Function to generate a random number
int random_number(int min, int max) {
    return min + (rand() % (max - min + 1));
}

// Function to generate a bingo card
void generate_card() {
    int i, j, k;

    // Clear the card
    for (i = 0; i < CARD_SIZE; i++) {
        for (j = 0; j < CARD_SIZE; j++) {
            card[i][j] = 0;
        }
    }

    // Generate random numbers for the card
    for (i = 0; i < CARD_SIZE; i++) {
        for (j = 0; j < CARD_SIZE; j++) {
            k = random_number(1, BALLS_TO_DRAW);
            while (card[i][j] == 0) {
                if (drawn[k] == 0) {
                    card[i][j] = k;
                    drawn[k] = 1;
                } else {
                    k = random_number(1, BALLS_TO_DRAW);
                }
            }
        }
    }
}

// Function to draw a ball
int draw_ball() {
    int ball;

    // Generate a random number for the ball
    ball = random_number(1, BALLS_TO_DRAW);

    // Mark the ball as drawn
    drawn[ball] = 1;

    // Return the ball
    return ball;
}

// Function to check if a card has won
int check_card() {
    int i, j;
    int bingo = 0;

    // Check rows
    for (i = 0; i < CARD_SIZE; i++) {
        bingo = 1;
        for (j = 0; j < CARD_SIZE; j++) {
            if (drawn[card[i][j]] == 0) {
                bingo = 0;
            }
        }
        if (bingo == 1) {
            return 1;
        }
    }

    // Check columns
    for (j = 0; j < CARD_SIZE; j++) {
        bingo = 1;
        for (i = 0; i < CARD_SIZE; i++) {
            if (drawn[card[i][j]] == 0) {
                bingo = 0;
            }
        }
        if (bingo == 1) {
            return 1;
        }
    }

    // Check diagonals
    bingo = 1;
    for (i = 0; i < CARD_SIZE; i++) {
        if (drawn[card[i][i]] == 0) {
            bingo = 0;
        }
    }
    if (bingo == 1) {
        return 1;
    }

    bingo = 1;
    for (i = 0; i < CARD_SIZE; i++) {
        if (drawn[card[i][CARD_SIZE - 1 - i]] == 0) {
            bingo = 0;
        }
    }
    if (bingo == 1) {
        return 1;
    }

    // No bingo
    return 0;
}

// Main function
int main() {
    int i, j, ball, bingo;

    // Initialize the random number generator
    srand(time(NULL));

    // Generate a bingo card
    generate_card();

    // Print the bingo card
    printf("Bingo card:\n");
    for (i = 0; i < CARD_SIZE; i++) {
        for (j = 0; j < CARD_SIZE; j++) {
            printf("%2d ", card[i][j]);
        }
        printf("\n");
    }

    // Draw balls until someone wins
    bingo = 0;
    while (bingo == 0) {
        // Draw a ball
        ball = draw_ball();

        // Print the drawn ball
        printf("Ball drawn: %d\n", ball);

        // Check if a card has won
        bingo = check_card();
    }

    // Print the winning card
    printf("Winning card:\n");
    for (i = 0; i < CARD_SIZE; i++) {
        for (j = 0; j < CARD_SIZE; j++) {
            printf("%2d ", card[i][j]);
        }
        printf("\n");
    }

    return 0;
}