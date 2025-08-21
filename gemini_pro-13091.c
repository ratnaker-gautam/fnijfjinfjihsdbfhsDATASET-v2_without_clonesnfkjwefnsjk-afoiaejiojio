//GEMINI-pro DATASET v1.0 Category: Bingo Simulator ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_COLS 5
#define NUM_ROWS 5

// Function to generate a random number between min and max
int random_range(int min, int max) {
    return rand() % (max - min + 1) + min;
}

// Function to print a 2D array
void print_array(int arr[NUM_ROWS][NUM_COLS]) {
    for (int i = 0; i < NUM_ROWS; i++) {
        for (int j = 0; j < NUM_COLS; j++) {
            printf("%d ", arr[i][j]);
        }
        printf("\n");
    }
}

// Function to check if a number is in a 2D array
int check_array(int arr[NUM_ROWS][NUM_COLS], int num) {
    for (int i = 0; i < NUM_ROWS; i++) {
        for (int j = 0; j < NUM_COLS; j++) {
            if (arr[i][j] == num) {
                return 1;
            }
        }
    }
    return 0;
}

// Function to generate a random bingo card
void generate_card(int card[NUM_ROWS][NUM_COLS]) {
    // Initialize the card to all zeros
    for (int i = 0; i < NUM_ROWS; i++) {
        for (int j = 0; j < NUM_COLS; j++) {
            card[i][j] = 0;
        }
    }

    // Generate a random number for each cell
    for (int i = 0; i < NUM_ROWS; i++) {
        for (int j = 0; j < NUM_COLS; j++) {
            int num;
            do {
                num = random_range(1, 99);
            } while (check_array(card, num));
            card[i][j] = num;
        }
    }
}

// Function to play a round of bingo
void play_round(int card[NUM_ROWS][NUM_COLS], int num) {
    // Check if the number is on the card
    if (check_array(card, num)) {
        // Mark the number as called
        for (int i = 0; i < NUM_ROWS; i++) {
            for (int j = 0; j < NUM_COLS; j++) {
                if (card[i][j] == num) {
                    card[i][j] = -1;
                }
            }
        }

        // Check if the player has won
        int won = 1;
        for (int i = 0; i < NUM_ROWS; i++) {
            int row_win = 1;
            int col_win = 1;
            for (int j = 0; j < NUM_COLS; j++) {
                if (card[i][j] != -1) {
                    row_win = 0;
                }
                if (card[j][i] != -1) {
                    col_win = 0;
                }
            }
            if (row_win || col_win) {
                won = 1;
            }
        }

        if (won) {
            printf("You win!\n");
        }
    } else {
        printf("That number is not on your card.\n");
    }
}

int main() {
    // Seed the random number generator
    srand(time(NULL));

    // Generate a random bingo card
    int card[NUM_ROWS][NUM_COLS];
    generate_card(card);

    // Print the bingo card
    printf("Your bingo card:\n");
    print_array(card);

    // Play the game
    int num;
    while (1) {
        // Get a random number
        num = random_range(1, 99);

        // Play a round of bingo
        play_round(card, num);

        // Check if the player wants to continue playing
        char input;
        printf("Do you want to continue playing? (y/n) ");
        scanf(" %c", &input);
        if (input == 'n') {
            break;
        }
    }

    return 0;
}