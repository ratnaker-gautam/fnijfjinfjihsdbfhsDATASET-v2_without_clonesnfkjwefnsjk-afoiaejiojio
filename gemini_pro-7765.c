//GEMINI-pro DATASET v1.0 Category: Bingo Simulator ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Bingo card dimensions
#define CARD_WIDTH 5
#define CARD_HEIGHT 5

// Number of balls to draw
#define NUM_BALLS 75

// Bingo card
int card[CARD_HEIGHT][CARD_WIDTH];

// Array of drawn balls
int drawn_balls[NUM_BALLS];

// Function to initialize the bingo card
void init_card() {
    // Seed the random number generator
    srand(time(NULL));

    // Generate random numbers for the bingo card
    for (int i = 0; i < CARD_HEIGHT; i++) {
        for (int j = 0; j < CARD_WIDTH; j++) {
            card[i][j] = rand() % 75 + 1;
        }
    }
}

// Function to draw a ball
int draw_ball() {
    // Generate a random number between 1 and 75
    int ball = rand() % 75 + 1;

    // Check if the ball has already been drawn
    for (int i = 0; i < NUM_BALLS; i++) {
        if (drawn_balls[i] == ball) {
            // Draw a new ball
            return draw_ball();
        }
    }

    // Add the ball to the array of drawn balls
    drawn_balls[NUM_BALLS] = ball;

    // Return the ball
    return ball;
}

// Function to check if a card has won
int check_card(int card[CARD_HEIGHT][CARD_WIDTH], int drawn_balls[NUM_BALLS]) {
    // Check for a horizontal win
    for (int i = 0; i < CARD_HEIGHT; i++) {
        int count = 0;
        for (int j = 0; j < CARD_WIDTH; j++) {
            for (int k = 0; k < NUM_BALLS; k++) {
                if (card[i][j] == drawn_balls[k]) {
                    count++;
                }
            }
        }
        if (count == CARD_WIDTH) {
            return 1;
        }
    }

    // Check for a vertical win
    for (int j = 0; j < CARD_WIDTH; j++) {
        int count = 0;
        for (int i = 0; i < CARD_HEIGHT; i++) {
            for (int k = 0; k < NUM_BALLS; k++) {
                if (card[i][j] == drawn_balls[k]) {
                    count++;
                }
            }
        }
        if (count == CARD_HEIGHT) {
            return 1;
        }
    }

    // Check for a diagonal win
    int count_diag1 = 0;
    int count_diag2 = 0;
    for (int i = 0; i < CARD_HEIGHT; i++) {
        for (int k = 0; k < NUM_BALLS; k++) {
            if (card[i][i] == drawn_balls[k]) {
                count_diag1++;
            }
            if (card[i][CARD_WIDTH - i - 1] == drawn_balls[k]) {
                count_diag2++;
            }
        }
    }
    if (count_diag1 == CARD_HEIGHT || count_diag2 == CARD_HEIGHT) {
        return 1;
    }

    // No win
    return 0;
}

// Function to print the bingo card
void print_card(int card[CARD_HEIGHT][CARD_WIDTH]) {
    for (int i = 0; i < CARD_HEIGHT; i++) {
        for (int j = 0; j < CARD_WIDTH; j++) {
            printf("%2d ", card[i][j]);
        }
        printf("\n");
    }
}

// Function to print the drawn balls
void print_drawn_balls(int drawn_balls[NUM_BALLS]) {
    for (int i = 0; i < NUM_BALLS; i++) {
        printf("%2d ", drawn_balls[i]);
    }
    printf("\n");
}

int main() {
    // Initialize the bingo card
    init_card();

    // Print the bingo card
    printf("Bingo card:\n");
    print_card(card);

    // Draw balls until someone wins
    int winner = 0;
    int num_balls_drawn = 0;
    while (!winner) {
        // Draw a ball
        int ball = draw_ball();

        // Print the drawn balls
        printf("Drawn balls:\n");
        print_drawn_balls(drawn_balls);

        // Check if a card has won
        winner = check_card(card, drawn_balls);

        // Increment the number of balls drawn
        num_balls_drawn++;
    }

    // Print the winning card
    printf("Winning card:\n");
    print_card(card);

    // Print the number of balls drawn
    printf("Number of balls drawn: %d\n", num_balls_drawn);

    return 0;
}