//GEMINI-pro DATASET v1.0 Category: Bingo Simulator ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the bingo card size
#define CARD_SIZE 5

// Define the number of rows and columns in the bingo card
#define NUM_ROWS 5
#define NUM_COLS 5

// Define the maximum number that can be drawn
#define MAX_NUM 75

// Define the number of numbers to draw
#define NUM_DRAWS 5

// Create a struct to represent a bingo card
typedef struct {
    int numbers[CARD_SIZE][CARD_SIZE];
    int marked[CARD_SIZE][CARD_SIZE];
} BingoCard;

// Create a function to generate a random number
int generate_random_number(int max) {
    return rand() % max + 1;
}

// Create a function to initialize a bingo card
void initialize_bingo_card(BingoCard *card) {
    // Iterate over the rows and columns of the card
    for (int i = 0; i < NUM_ROWS; i++) {
        for (int j = 0; j < NUM_COLS; j++) {
            // Generate a random number and assign it to the card
            card->numbers[i][j] = generate_random_number(MAX_NUM);
            // Mark the number as unmarked
            card->marked[i][j] = 0;
        }
    }
}

// Create a function to print a bingo card
void print_bingo_card(BingoCard *card) {
    // Iterate over the rows and columns of the card
    for (int i = 0; i < NUM_ROWS; i++) {
        for (int j = 0; j < NUM_COLS; j++) {
            // Print the number
            printf("%d ", card->numbers[i][j]);
        }
        // Print a newline
        printf("\n");
    }
}

// Create a function to mark a number on a bingo card
void mark_number(BingoCard *card, int number) {
    // Iterate over the rows and columns of the card
    for (int i = 0; i < NUM_ROWS; i++) {
        for (int j = 0; j < NUM_COLS; j++) {
            // If the number matches the number on the card, mark it
            if (card->numbers[i][j] == number) {
                card->marked[i][j] = 1;
            }
        }
    }
}

// Create a function to check if a bingo card has won
int check_for_win(BingoCard *card) {
    // Check for horizontal wins
    for (int i = 0; i < NUM_ROWS; i++) {
        int count = 0;
        for (int j = 0; j < NUM_COLS; j++) {
            if (card->marked[i][j]) {
                count++;
            }
        }
        if (count == NUM_COLS) {
            return 1;
        }
    }

    // Check for vertical wins
    for (int i = 0; i < NUM_COLS; i++) {
        int count = 0;
        for (int j = 0; j < NUM_ROWS; j++) {
            if (card->marked[j][i]) {
                count++;
            }
        }
        if (count == NUM_ROWS) {
            return 1;
        }
    }

    // Check for diagonal wins
    int count1 = 0;
    int count2 = 0;
    for (int i = 0; i < NUM_ROWS; i++) {
        if (card->marked[i][i]) {
            count1++;
        }
        if (card->marked[i][NUM_COLS - i - 1]) {
            count2++;
        }
    }
    if (count1 == NUM_ROWS || count2 == NUM_ROWS) {
        return 1;
    }

    // No win yet
    return 0;
}

// Create a function to play a game of bingo
void play_bingo() {
    // Create a bingo card
    BingoCard card;

    // Initialize the bingo card
    initialize_bingo_card(&card);

    // Print the bingo card
    printf("Your bingo card:\n");
    print_bingo_card(&card);

    // Draw numbers and mark them on the bingo card
    for (int i = 0; i < NUM_DRAWS; i++) {
        // Generate a random number
        int number = generate_random_number(MAX_NUM);

        // Mark the number on the bingo card
        mark_number(&card, number);

        // Print the drawn number
        printf("Drawn number: %d\n", number);

        // Check if the bingo card has won
        if (check_for_win(&card)) {
            // Bingo!
            printf("Bingo!\n");
            return;
        }
    }

    // No bingo
    printf("No bingo\n");
}

// Main function
int main() {
    // Set the random seed
    srand(time(NULL));

    // Play a game of bingo
    play_bingo();

    return 0;
}