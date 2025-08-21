//GEMINI-pro DATASET v1.0 Category: Bingo Simulator ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the bingo card size
#define CARD_SIZE 5

// Define the number of balls to draw
#define NUM_BALLS 75

// Define the bingo card
int bingo_card[CARD_SIZE][CARD_SIZE];

// Define the bingo ball array
int bingo_balls[NUM_BALLS];

// Generate a random bingo card
void generate_bingo_card() {
    // Seed the random number generator
    srand(time(NULL));

    // Generate the bingo card
    for (int i = 0; i < CARD_SIZE; i++) {
        for (int j = 0; j < CARD_SIZE; j++) {
            bingo_card[i][j] = rand() % NUM_BALLS + 1;
        }
    }
}

// Generate a random bingo ball
int generate_bingo_ball() {
    // Seed the random number generator
    srand(time(NULL));

    // Generate the bingo ball
    return rand() % NUM_BALLS + 1;
}

// Check if the bingo card has won
int check_bingo_card() {
    // Check if the bingo card has won horizontally
    for (int i = 0; i < CARD_SIZE; i++) {
        if (bingo_card[i][0] == bingo_card[i][1] && bingo_card[i][1] == bingo_card[i][2] && bingo_card[i][2] == bingo_card[i][3] && bingo_card[i][3] == bingo_card[i][4]) {
            return 1;
        }
    }

    // Check if the bingo card has won vertically
    for (int i = 0; i < CARD_SIZE; i++) {
        if (bingo_card[0][i] == bingo_card[1][i] && bingo_card[1][i] == bingo_card[2][i] && bingo_card[2][i] == bingo_card[3][i] && bingo_card[3][i] == bingo_card[4][i]) {
            return 1;
        }
    }

    // Check if the bingo card has won diagonally
    if (bingo_card[0][0] == bingo_card[1][1] && bingo_card[1][1] == bingo_card[2][2] && bingo_card[2][2] == bingo_card[3][3] && bingo_card[3][3] == bingo_card[4][4]) {
        return 1;
    }

    if (bingo_card[0][4] == bingo_card[1][3] && bingo_card[1][3] == bingo_card[2][2] && bingo_card[2][2] == bingo_card[3][1] && bingo_card[3][1] == bingo_card[4][0]) {
        return 1;
    }

    // The bingo card has not won
    return 0;
}

// Print the bingo card
void print_bingo_card() {
    for (int i = 0; i < CARD_SIZE; i++) {
        for (int j = 0; j < CARD_SIZE; j++) {
            printf("%d ", bingo_card[i][j]);
        }
        printf("\n");
    }
}

// Play bingo
void play_bingo() {
    // Generate the bingo card
    generate_bingo_card();

    // Print the bingo card
    printf("Your bingo card:\n");
    print_bingo_card();

    // Draw the bingo balls
    for (int i = 0; i < NUM_BALLS; i++) {
        // Generate the bingo ball
        int bingo_ball = generate_bingo_ball();

        // Check if the bingo card has won
        if (check_bingo_card()) {
            printf("You won!\n");
            break;
        }
    }

    // The bingo card did not win
    printf("You did not win.\n");
}

int main() {
    // Play bingo
    play_bingo();

    return 0;
}