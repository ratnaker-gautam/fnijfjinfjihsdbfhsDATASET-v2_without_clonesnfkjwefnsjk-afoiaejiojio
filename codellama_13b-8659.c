//Code Llama-13B DATASET v1.0 Category: Bingo Simulator ; Style: paranoid
/*
 * Paranoid Bingo Simulator
 * Simulates a game of bingo using a paranoid approach
 */

#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define NUM_CARDS 5
#define NUM_NUMBERS 75

int main(void) {
    // Set up game board
    char board[NUM_CARDS][NUM_NUMBERS];
    for (int i = 0; i < NUM_CARDS; i++) {
        for (int j = 0; j < NUM_NUMBERS; j++) {
            board[i][j] = ' ';
        }
    }

    // Generate random numbers
    int numbers[NUM_NUMBERS];
    srand(time(NULL));
    for (int i = 0; i < NUM_NUMBERS; i++) {
        numbers[i] = rand() % 75 + 1;
    }

    // Simulate game
    int num_cards_remaining = NUM_CARDS;
    while (num_cards_remaining > 0) {
        // Draw a number
        int num = numbers[rand() % NUM_NUMBERS];

        // Check if number has been called
        for (int i = 0; i < NUM_CARDS; i++) {
            if (board[i][num - 1] == ' ') {
                board[i][num - 1] = 'X';
                num_cards_remaining--;
                break;
            }
        }

        // Print board
        for (int i = 0; i < NUM_CARDS; i++) {
            for (int j = 0; j < NUM_NUMBERS; j++) {
                printf("%c ", board[i][j]);
            }
            printf("\n");
        }
        printf("\n");

        // Check if game is over
        if (num_cards_remaining == 0) {
            printf("GAME OVER\n");
            break;
        }
    }

    return 0;
}