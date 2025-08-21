//GEMINI-pro DATASET v1.0 Category: Memory Game ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>

#define NUM_PAIRS 8
#define BOARD_SIZE (NUM_PAIRS * 2)

// Card state
typedef enum {
    HIDDEN,
    SHOWN,
    MATCHED
} card_state;

// Card data structure
typedef struct {
    int value;
    card_state state;
} card;

// Game board
card board[BOARD_SIZE];

// Game state
bool game_over = false;
int num_moves = 0;
int num_matches = 0;

// Function to initialize the game board
void init_board() {
    // Create an array of unique values
    int values[NUM_PAIRS];
    for (int i = 0; i < NUM_PAIRS; i++) {
        values[i] = i;
    }

    // Shuffle the array
    srand(time(NULL));
    for (int i = 0; i < NUM_PAIRS; i++) {
        int j = rand() % NUM_PAIRS;
        int temp = values[i];
        values[i] = values[j];
        values[j] = temp;
    }

    // Create the game board
    for (int i = 0; i < BOARD_SIZE; i++) {
        board[i].value = values[i / 2];
        board[i].state = HIDDEN;
    }
}

// Function to print the game board
void print_board() {
    printf("   ");
    for (int i = 0; i < BOARD_SIZE; i++) {
        printf("%2d ", i + 1);
    }
    printf("\n");

    for (int i = 0; i < BOARD_SIZE; i++) {
        if (i % 2 == 0) {
            printf("%2d ", i / 2 + 1);
        }

        switch (board[i].state) {
            case HIDDEN:
                printf("[_] ");
                break;
            case SHOWN:
                printf("[%d] ", board[i].value);
                break;
            case MATCHED:
                printf("[X] ");
                break;
        }
    }

    printf("\n\n");
}

// Function to get a valid user input
int get_input() {
    int input;
    while (true) {
        printf("Enter a card number (1-%d): ", BOARD_SIZE);
        scanf("%d", &input);

        if (input >= 1 && input <= BOARD_SIZE) {
            return input - 1;
        } else {
            printf("Invalid input. Please try again.\n");
        }
    }
}

// Function to handle a user's turn
void take_turn() {
    // Get the user's first card choice
    int first_choice = get_input();

    // Reveal the first card
    board[first_choice].state = SHOWN;

    // Print the board
    print_board();

    // Get the user's second card choice
    int second_choice = get_input();

    // Reveal the second card
    board[second_choice].state = SHOWN;

    // Print the board
    print_board();

    // Check if the cards match
    if (board[first_choice].value == board[second_choice].value) {
        // The cards match
        board[first_choice].state = MATCHED;
        board[second_choice].state = MATCHED;
        num_matches++;

        printf("Match found!\n");
    } else {
        // The cards don't match
        board[first_choice].state = HIDDEN;
        board[second_choice].state = HIDDEN;

        printf("No match.\n");
    }

    num_moves++;

    // Check if the game is over
    if (num_matches == NUM_PAIRS) {
        game_over = true;
        printf("Congratulations! You won in %d moves.\n", num_moves);
    }
}

// Main function
int main() {
    // Initialize the game board
    init_board();

    // Print the board
    print_board();

    // While the game is not over
    while (!game_over) {
        take_turn();
    }

    return 0;
}