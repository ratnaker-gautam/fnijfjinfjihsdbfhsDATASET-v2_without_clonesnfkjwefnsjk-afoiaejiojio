//GEMINI-pro DATASET v1.0 Category: Bingo Simulator ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Bingo card dimensions
#define CARD_ROWS 5
#define CARD_COLS 5

// Maximum number on a bingo card
#define MAX_NUMBER 75

// Number of players
#define NUM_PLAYERS 4

// Array of player cards
int cards[NUM_PLAYERS][CARD_ROWS][CARD_COLS];

// Array of called numbers
int called_numbers[MAX_NUMBER];

// Current number of called numbers
int num_called = 0;

// Function to initialize the bingo cards
void init_cards() {
    for (int i = 0; i < NUM_PLAYERS; i++) {
        for (int j = 0; j < CARD_ROWS; j++) {
            for (int k = 0; k < CARD_COLS; k++) {
                cards[i][j][k] = -1;
            }
        }
    }
}

// Function to generate a random number between 1 and MAX_NUMBER
int get_random_number() {
    return (rand() % MAX_NUMBER) + 1;
}

// Function to fill a bingo card with unique random numbers
void fill_card(int card[CARD_ROWS][CARD_COLS]) {
    int numbers[MAX_NUMBER];
    for (int i = 0; i < MAX_NUMBER; i++) {
        numbers[i] = i + 1;
    }

    for (int i = 0; i < CARD_ROWS; i++) {
        for (int j = 0; j < CARD_COLS; j++) {
            int index = rand() % (MAX_NUMBER - (i * CARD_COLS + j));
            int number = numbers[index];

            card[i][j] = number;

            // Remove the number from the array so it can't be used again
            for (int k = index; k < MAX_NUMBER - (i * CARD_COLS + j); k++) {
                numbers[k] = numbers[k + 1];
            }
        }
    }
}

// Function to call a random number
int call_number() {
    int number = get_random_number();

    // Make sure the number hasn't already been called
    while (called_numbers[number - 1] != 0) {
        number = get_random_number();
    }

    // Mark the number as called
    called_numbers[number - 1] = 1;

    return number;
}

// Function to check if a player has won
int check_win(int card[CARD_ROWS][CARD_COLS]) {
    // Check rows
    for (int i = 0; i < CARD_ROWS; i++) {
        int count = 0;
        for (int j = 0; j < CARD_COLS; j++) {
            if (card[i][j] == -1) {
                break;
            } else {
                count++;
            }
        }
        if (count == CARD_COLS) {
            return 1;
        }
    }

    // Check columns
    for (int j = 0; j < CARD_COLS; j++) {
        int count = 0;
        for (int i = 0; i < CARD_ROWS; i++) {
            if (card[i][j] == -1) {
                break;
            } else {
                count++;
            }
        }
        if (count == CARD_ROWS) {
            return 1;
        }
    }

    // Check diagonals
    int count1 = 0;
    int count2 = 0;
    for (int i = 0; i < CARD_ROWS; i++) {
        if (card[i][i] == -1) {
            break;
        } else {
            count1++;
        }
    }
    for (int i = 0; i < CARD_ROWS; i++) {
        if (card[i][CARD_ROWS - i - 1] == -1) {
            break;
        } else {
            count2++;
        }
    }
    if (count1 == CARD_ROWS || count2 == CARD_ROWS) {
        return 1;
    }

    return 0;
}

// Function to print a bingo card
void print_card(int card[CARD_ROWS][CARD_COLS]) {
    for (int i = 0; i < CARD_ROWS; i++) {
        for (int j = 0; j < CARD_COLS; j++) {
            if (card[i][j] == -1) {
                printf("  ");
            } else {
                printf("%2d ", card[i][j]);
            }
        }
        printf("\n");
    }
}

// Main function
int main() {
    // Initialize the random number generator
    srand(time(NULL));

    // Initialize the bingo cards
    init_cards();

    // Fill the bingo cards with unique random numbers
    for (int i = 0; i < NUM_PLAYERS; i++) {
        fill_card(cards[i]);
    }

    // Print the bingo cards
    for (int i = 0; i < NUM_PLAYERS; i++) {
        printf("Player %d's card:\n", i + 1);
        print_card(cards[i]);
        printf("\n");
    }

    // Initialize the array of called numbers
    for (int i = 0; i < MAX_NUMBER; i++) {
        called_numbers[i] = 0;
    }

    // Game loop
    while (1) {
        // Call a random number
        int number = call_number();

        // Print the called number
        printf("Number called: %d\n", number);

        // Check if any players have won
        for (int i = 0; i < NUM_PLAYERS; i++) {
            if (check_win(cards[i])) {
                printf("Player %d has won!\n", i + 1);
                return 0;
            }
        }
    }

    return 0;
}