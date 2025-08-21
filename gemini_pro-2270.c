//GEMINI-pro DATASET v1.0 Category: Memory Game ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define NUM_CARDS 16
#define NUM_PAIRS (NUM_CARDS / 2)

typedef struct {
    int value;
    int is_matched;
} card_t;

void print_board(card_t *board) {
    for (int i = 0; i < NUM_CARDS; i++) {
        if (board[i].is_matched) {
            printf("[%d] ", board[i].value);
        } else {
            printf("[?] ");
        }
        if ((i + 1) % 4 == 0) {
            printf("\n");
        }
    }
}

int get_input() {
    int input;
    while (1) {
        printf("Enter the index of the first card (0-15): ");
        scanf("%d", &input);
        if (input >= 0 && input < NUM_CARDS) {
            return input;
        } else {
            printf("Invalid input. Please try again.\n");
        }
    }
}

int main() {
    // Initialize the random number generator
    srand(time(NULL));

    // Create the board
    card_t board[NUM_CARDS];
    for (int i = 0; i < NUM_PAIRS; i++) {
        // Generate a random value for the pair
        int value = rand() % NUM_PAIRS;

        // Set the values of the two cards in the pair
        board[2 * i].value = value;
        board[2 * i + 1].value = value;

        // Mark the cards as unmatched
        board[2 * i].is_matched = 0;
        board[2 * i + 1].is_matched = 0;
    }

    // Shuffle the board
    for (int i = 0; i < NUM_CARDS; i++) {
        int r = rand() % NUM_CARDS;
        card_t temp = board[i];
        board[i] = board[r];
        board[r] = temp;
    }

    // Play the game
    int num_matched = 0;
    int first_card_index = -1;
    int second_card_index = -1;
    while (num_matched < NUM_PAIRS) {
        // Print the board
        print_board(board);

        // Get the input for the first card
        first_card_index = get_input();

        // Get the input for the second card
        second_card_index = get_input();

        // Check if the cards match
        if (board[first_card_index].value == board[second_card_index].value) {
            // The cards match. Mark them as matched and increment the number of matched pairs.
            board[first_card_index].is_matched = 1;
            board[second_card_index].is_matched = 1;
            num_matched++;
        } else {
            // The cards do not match. Reset the first card index and continue.
            first_card_index = -1;
        }
    }

    // Print the final board
    print_board(board);

    // Congratulate the player
    printf("Congratulations! You found all the matching pairs.\n");

    return 0;
}