//GEMINI-pro DATASET v1.0 Category: Bingo Simulator ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BINGO_SIZE 5
#define BINGO_NUMBERS 75

struct bingo_card {
    int numbers[BINGO_SIZE][BINGO_SIZE];
    int marked[BINGO_SIZE][BINGO_SIZE];
};

struct bingo_game {
    int numbers[BINGO_NUMBERS];
    int numbers_drawn;
};

int main() {
    // Create a bingo game
    struct bingo_game game;

    // Initialize the game numbers
    for (int i = 0; i < BINGO_NUMBERS; i++) {
        game.numbers[i] = i + 1;
    }

    // Shuffle the game numbers
    srand(time(NULL));
    for (int i = 0; i < BINGO_NUMBERS; i++) {
        int j = rand() % BINGO_NUMBERS;
        int temp = game.numbers[i];
        game.numbers[i] = game.numbers[j];
        game.numbers[j] = temp;
    }

    // Create a bingo card
    struct bingo_card card;

    // Initialize the card numbers
    for (int i = 0; i < BINGO_SIZE; i++) {
        for (int j = 0; j < BINGO_SIZE; j++) {
            card.numbers[i][j] = 0;
            card.marked[i][j] = 0;
        }
    }

    // Generate random numbers for the card
    for (int i = 0; i < BINGO_SIZE; i++) {
        for (int j = 0; j < BINGO_SIZE; j++) {
            int number = rand() % BINGO_NUMBERS;
            if (card.numbers[i][j] == 0) {
                card.numbers[i][j] = game.numbers[number];
            }
        }
    }

    // Sort the card numbers
    for (int i = 0; i < BINGO_SIZE; i++) {
        for (int j = 0; j < BINGO_SIZE; j++) {
            for (int k = 0; k < BINGO_SIZE; k++) {
                if (card.numbers[i][j] < card.numbers[i][k]) {
                    int temp = card.numbers[i][j];
                    card.numbers[i][j] = card.numbers[i][k];
                    card.numbers[i][k] = temp;
                }
            }
        }
    }

    // Print the bingo card
    printf("Your bingo card:\n");
    for (int i = 0; i < BINGO_SIZE; i++) {
        for (int j = 0; j < BINGO_SIZE; j++) {
            printf("%d ", card.numbers[i][j]);
        }
        printf("\n");
    }

    // Play the bingo game
    int bingo = 0;
    while (!bingo) {
        // Draw a number
        game.numbers_drawn++;
        int number = game.numbers[game.numbers_drawn - 1];

        // Mark the number on the card
        for (int i = 0; i < BINGO_SIZE; i++) {
            for (int j = 0; j < BINGO_SIZE; j++) {
                if (card.numbers[i][j] == number) {
                    card.marked[i][j] = 1;
                }
            }
        }

        // Check for bingo
        int rows = 0;
        int cols = 0;
        int diag1 = 0;
        int diag2 = 0;
        for (int i = 0; i < BINGO_SIZE; i++) {
            for (int j = 0; j < BINGO_SIZE; j++) {
                if (card.marked[i][j]) {
                    rows++;
                    cols++;
                    if (i == j) {
                        diag1++;
                    }
                    if (i + j == BINGO_SIZE - 1) {
                        diag2++;
                    }
                }
            }
        }
        if (rows == BINGO_SIZE || cols == BINGO_SIZE || diag1 == BINGO_SIZE || diag2 == BINGO_SIZE) {
            bingo = 1;
        }
    }

    // Print the winning card
    printf("Winning bingo card:\n");
    for (int i = 0; i < BINGO_SIZE; i++) {
        for (int j = 0; j < BINGO_SIZE; j++) {
            printf("%d ", card.numbers[i][j]);
        }
        printf("\n");
    }

    return 0;
}