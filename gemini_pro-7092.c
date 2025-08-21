//GEMINI-pro DATASET v1.0 Category: Bingo Simulator ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Bingo card dimensions
#define CARD_WIDTH 5
#define CARD_HEIGHT 5

// Number of balls to draw
#define NUM_BALLS 75

// Bingo card
int card[CARD_WIDTH][CARD_HEIGHT];

// Array of ball numbers
int balls[NUM_BALLS];

// Function to generate a random bingo card
void generate_card() {
    // Initialize the card to all 0s
    for (int i = 0; i < CARD_WIDTH; i++) {
        for (int j = 0; j < CARD_HEIGHT; j++) {
            card[i][j] = 0;
        }
    }

    // Generate random numbers for the card
    for (int i = 0; i < CARD_WIDTH; i++) {
        for (int j = 0; j < CARD_HEIGHT; j++) {
            int number;
            do {
                number = rand() % NUM_BALLS + 1;
            } while (card[i][j] == number);
            card[i][j] = number;
        }
    }
}

// Function to print the bingo card
void print_card() {
    printf("  B  I  N  G  O\n");
    printf("+---+---+---+---+---+\n");
    for (int i = 0; i < CARD_WIDTH; i++) {
        printf("|");
        for (int j = 0; j < CARD_HEIGHT; j++) {
            printf(" %2d |", card[i][j]);
        }
        printf("\n+---+---+---+---+---+\n");
    }
}

// Function to generate the array of ball numbers
void generate_balls() {
    // Initialize the array to all 0s
    for (int i = 0; i < NUM_BALLS; i++) {
        balls[i] = 0;
    }

    // Generate random numbers for the array
    for (int i = 0; i < NUM_BALLS; i++) {
        int number;
        do {
            number = rand() % NUM_BALLS + 1;
        } while (balls[i] == number);
        balls[i] = number;
    }
}

// Function to draw a ball
int draw_ball() {
    // Get a random index in the array of ball numbers
    int index = rand() % NUM_BALLS;

    // Get the ball number at that index
    int ball = balls[index];

    // Remove the ball from the array
    for (int i = index; i < NUM_BALLS - 1; i++) {
        balls[i] = balls[i + 1];
    }

    // Return the ball number
    return ball;
}

// Function to check if the card has a bingo
int check_bingo() {
    // Check for horizontal bingos
    for (int i = 0; i < CARD_WIDTH; i++) {
        int count = 0;
        for (int j = 0; j < CARD_HEIGHT; j++) {
            if (card[i][j] == 0) {
                count++;
            }
        }
        if (count == 5) {
            return 1;
        }
    }

    // Check for vertical bingos
    for (int i = 0; i < CARD_HEIGHT; i++) {
        int count = 0;
        for (int j = 0; j < CARD_WIDTH; j++) {
            if (card[j][i] == 0) {
                count++;
            }
        }
        if (count == 5) {
            return 1;
        }
    }

    // Check for diagonal bingos
    if (card[0][0] == 0 && card[1][1] == 0 && card[2][2] == 0 && card[3][3] == 0 && card[4][4] == 0) {
        return 1;
    }
    if (card[0][4] == 0 && card[1][3] == 0 && card[2][2] == 0 && card[3][1] == 0 && card[4][0] == 0) {
        return 1;
    }

    // No bingo
    return 0;
}

// Main function
int main() {
    // Seed the random number generator
    srand(time(NULL));

    // Generate a bingo card
    generate_card();

    // Print the bingo card
    print_card();

    // Generate the array of ball numbers
    generate_balls();

    // Draw balls until there is a bingo
    int ball;
    int count = 0;
    do {
        // Draw a ball
        ball = draw_ball();

        // Mark the ball on the card
        for (int i = 0; i < CARD_WIDTH; i++) {
            for (int j = 0; j < CARD_HEIGHT; j++) {
                if (card[i][j] == ball) {
                    card[i][j] = 0;
                }
            }
        }

        // Print the ball number
        printf("Ball drawn: %d\n", ball);

        // Check for a bingo
        if (check_bingo()) {
            break;
        }

        // Increment the count of balls drawn
        count++;
    } while (count < NUM_BALLS);

    // Print the number of balls drawn
    printf("Number of balls drawn: %d\n", count);

    // Print a message if there is a bingo
    if (check_bingo()) {
        printf("BINGO!\n");
    } else {
        printf("No bingo.\n");
    }

    return 0;
}