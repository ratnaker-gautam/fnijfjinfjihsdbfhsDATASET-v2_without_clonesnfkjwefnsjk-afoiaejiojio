//GEMINI-pro DATASET v1.0 Category: Memory Game ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define NUM_PAIRS 8
#define CARDS_PER_PAIR 2
#define BOARD_SIZE (NUM_PAIRS * CARDS_PER_PAIR)
#define MAX_TURNS 20

// Card type
typedef struct {
    int value;
    int flipped;
} Card;

// Game board
Card board[BOARD_SIZE];

// Current state of the game
int matched_pairs = 0;
int turns = 0;
int first_card_flipped = -1;

// Function to initialize the game board
void init_board() {
    // Initialize the random number generator
    srand(time(NULL));

    // Create an array of values to use for the cards
    int values[NUM_PAIRS];
    for (int i = 0; i < NUM_PAIRS; i++) {
        values[i] = i + 1;
    }

    // Shuffle the array of values
    for (int i = 0; i < NUM_PAIRS; i++) {
        int j = rand() % NUM_PAIRS;
        int temp = values[i];
        values[i] = values[j];
        values[j] = temp;
    }

    // Create the game board
    for (int i = 0; i < BOARD_SIZE; i++) {
        board[i].value = values[i / CARDS_PER_PAIR];
        board[i].flipped = 0;
    }
}

// Function to print the game board
void print_board() {
    // Clear the screen
    system("clear");

    // Print the board
    printf("  ");
    for (int i = 0; i < BOARD_SIZE; i++) {
        printf("%2d ", i + 1);
    }
    printf("\n");
    for (int i = 0; i < BOARD_SIZE; i++) {
        printf("%2d ", board[i].value);
    }
    printf("\n");
    for (int i = 0; i < BOARD_SIZE; i++) {
        printf("%2d ", board[i].flipped);
    }
    printf("\n");
}

// Function to get the player's input
int get_input() {
    int input;

    // Get the player's input
    printf("Enter the number of the card you want to flip: ");
    scanf("%d", &input);

    // Validate the player's input
    while (input < 1 || input > BOARD_SIZE || board[input - 1].flipped) {
        printf("Invalid input. Please enter a number between 1 and %d that is not already flipped: ", BOARD_SIZE);
        scanf("%d", &input);
    }

    return input;
}

// Function to check if the game is over
int is_game_over() {
    return matched_pairs == NUM_PAIRS;
}

// Function to play the game
void play_game() {
    // Initialize the game board
    init_board();

    // Print the game board
    print_board();

    // While the game is not over
    while (!is_game_over()) {
        // Get the player's input
        int input = get_input();

        // Flip the card
        board[input - 1].flipped = 1;

        // Print the game board
        print_board();

        // If this is the first card flipped
        if (first_card_flipped == -1) {
            first_card_flipped = input - 1;
        }
        // If this is the second card flipped
        else {
            // If the two cards match
            if (board[first_card_flipped].value == board[input - 1].value) {
                matched_pairs++;
                printf("Match!\n");
            }
            // If the two cards do not match
            else {
                printf("No match!\n");

                // Flip the cards back over
                board[first_card_flipped].flipped = 0;
                board[input - 1].flipped = 0;
            }

            // Reset the first card flipped
            first_card_flipped = -1;

            // Increment the number of turns
            turns++;

            // Print the game board
            print_board();
        }
    }

    // Print the game over message
    printf("Game over!\n");
    printf("You matched all %d pairs in %d turns.\n", NUM_PAIRS, turns);
}

// Main function
int main() {
    // Play the game
    play_game();

    return 0;
}