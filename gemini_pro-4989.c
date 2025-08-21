//GEMINI-pro DATASET v1.0 Category: Bingo Simulator ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the bingo board size
#define BOARD_SIZE 5

// Define the number of balls to draw
#define NUM_BALLS 75

// Declare the bingo board
int board[BOARD_SIZE][BOARD_SIZE];

// Declare the array of balls
int balls[NUM_BALLS];

// Declare the current ball index
int ball_index;

// Declare the function to initialize the bingo board
void init_board() {
    // Set all the values in the bingo board to 0
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            board[i][j] = 0;
        }
    }
}

// Declare the function to generate the balls
void generate_balls() {
    // Initialize the random number generator
    srand(time(NULL));

    // Generate the balls
    for (int i = 0; i < NUM_BALLS; i++) {
        balls[i] = rand() % NUM_BALLS + 1;
    }
}

// Declare the function to draw a ball
int draw_ball() {
    // Return the next ball in the array
    return balls[ball_index++];
}

// Declare the function to mark the board
void mark_board(int ball) {
    // Iterate over the bingo board
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            // If the ball matches the value in the bingo board, mark it
            if (board[i][j] == ball) {
                board[i][j] = -1;
            }
        }
    }
}

// Declare the function to check for a winner
int check_winner() {
    // Check for a horizontal winner
    for (int i = 0; i < BOARD_SIZE; i++) {
        int count = 0;
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (board[i][j] == -1) {
                count++;
            }
        }
        if (count == BOARD_SIZE) {
            return 1;
        }
    }

    // Check for a vertical winner
    for (int j = 0; j < BOARD_SIZE; j++) {
        int count = 0;
        for (int i = 0; i < BOARD_SIZE; i++) {
            if (board[i][j] == -1) {
                count++;
            }
        }
        if (count == BOARD_SIZE) {
            return 1;
        }
    }

    // Check for a diagonal winner
    int count = 0;
    for (int i = 0; i < BOARD_SIZE; i++) {
        if (board[i][i] == -1) {
            count++;
        }
    }
    if (count == BOARD_SIZE) {
        return 1;
    }

    count = 0;
    for (int i = 0; i < BOARD_SIZE; i++) {
        if (board[i][BOARD_SIZE - i - 1] == -1) {
            count++;
        }
    }
    if (count == BOARD_SIZE) {
        return 1;
    }

    // No winner yet
    return 0;
}

// Declare the main function
int main() {
    // Initialize the bingo board
    init_board();

    // Generate the balls
    generate_balls();

    // Draw balls until there is a winner
    while (!check_winner()) {
        // Draw a ball
        int ball = draw_ball();

        // Mark the board
        mark_board(ball);
    }

    // Print the winning board
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }

    // Print the winning message
    printf("Congratulations! You won!\n");

    return 0;
}