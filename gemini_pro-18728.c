//GEMINI-pro DATASET v1.0 Category: Bingo Simulator ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the Bingo board size
#define BOARD_SIZE 5

// Define the number of balls to draw
#define NUM_BALLS 75

// Define the Bingo card layout
int bingo_card[BOARD_SIZE][BOARD_SIZE] = {
    {1, 7, 13, 19, 25},
    {2, 8, 14, 20, 26},
    {3, 9, 15, 21, 27},
    {4, 10, 16, 22, 28},
    {5, 11, 17, 23, 29}
};

// Function to generate a random Bingo ball
int generate_ball() {
    return rand() % NUM_BALLS + 1;
}

// Function to mark a Bingo ball on a card
void mark_ball(int ball, int card[BOARD_SIZE][BOARD_SIZE]) {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (card[i][j] == ball) {
                card[i][j] = -1;
            }
        }
    }
}

// Function to check if a Bingo card has won
int check_win(int card[BOARD_SIZE][BOARD_SIZE]) {
    // Check for horizontal wins
    for (int i = 0; i < BOARD_SIZE; i++) {
        int count = 0;
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (card[i][j] == -1) {
                count++;
            }
        }
        if (count == BOARD_SIZE) {
            return 1;
        }
    }

    // Check for vertical wins
    for (int j = 0; j < BOARD_SIZE; j++) {
        int count = 0;
        for (int i = 0; i < BOARD_SIZE; i++) {
            if (card[i][j] == -1) {
                count++;
            }
        }
        if (count == BOARD_SIZE) {
            return 1;
        }
    }

    // Check for diagonal wins
    int count1 = 0;
    for (int i = 0; i < BOARD_SIZE; i++) {
        if (card[i][i] == -1) {
            count1++;
        }
    }
    if (count1 == BOARD_SIZE) {
        return 1;
    }

    int count2 = 0;
    for (int i = 0; i < BOARD_SIZE; i++) {
        if (card[i][BOARD_SIZE - 1 - i] == -1) {
            count2++;
        }
    }
    if (count2 == BOARD_SIZE) {
        return 1;
    }

    // No win
    return 0;
}

// Function to print a Bingo card
void print_card(int card[BOARD_SIZE][BOARD_SIZE]) {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            printf("%2d ", card[i][j]);
        }
        printf("\n");
    }
    printf("\n");
}

int main() {
    // Initialize the random number generator
    srand(time(NULL));

    // Create a Bingo card
    int my_card[BOARD_SIZE][BOARD_SIZE];
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            my_card[i][j] = bingo_card[i][j];
        }
    }

    // Draw Bingo balls until someone wins
    int balls_drawn = 0;
    while (!check_win(my_card)) {
        int ball = generate_ball();
        printf("Ball drawn: %d\n", ball);
        mark_ball(ball, my_card);
        balls_drawn++;
    }

    // Print the winning card
    printf("Winning card:\n");
    print_card(my_card);

    // Print the number of balls drawn
    printf("Number of balls drawn: %d\n", balls_drawn);

    return 0;
}