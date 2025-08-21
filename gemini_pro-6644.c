//GEMINI-pro DATASET v1.0 Category: Memory Game ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the dimensions of the game board
#define BOARD_ROWS 4
#define BOARD_COLS 4

// Define the number of cards in the game
#define NUM_CARDS 8

// Define the states of a card
typedef enum {
    CARD_HIDDEN,
    CARD_SHOWN,
    CARD_MATCHED
} CardState;

// Define the structure of a card
typedef struct {
    int value;
    CardState state;
} Card;

// Define the structure of the game board
typedef struct {
    Card cards[BOARD_ROWS][BOARD_COLS];
} Board;

// Function to initialize the game board
void initialize_board(Board *board) {
    // Create an array of values for the cards
    int values[NUM_CARDS];
    for (int i = 0; i < NUM_CARDS; i++) {
        values[i] = i / 2;
    }

    // Shuffle the array of values
    srand(time(NULL));
    for (int i = 0; i < NUM_CARDS; i++) {
        int r = rand() % (NUM_CARDS - i);
        int temp = values[i];
        values[i] = values[r];
        values[r] = temp;
    }

    // Assign the values to the cards on the board
    int index = 0;
    for (int i = 0; i < BOARD_ROWS; i++) {
        for (int j = 0; j < BOARD_COLS; j++) {
            board->cards[i][j].value = values[index];
            index++;
        }
    }

    // Hide all the cards
    for (int i = 0; i < BOARD_ROWS; i++) {
        for (int j = 0; j < BOARD_COLS; j++) {
            board->cards[i][j].state = CARD_HIDDEN;
        }
    }
}

// Function to print the game board
void print_board(Board *board) {
    for (int i = 0; i < BOARD_ROWS; i++) {
        for (int j = 0; j < BOARD_COLS; j++) {
            switch (board->cards[i][j].state) {
                case CARD_HIDDEN:
                    printf("  ");
                    break;
                case CARD_SHOWN:
                    printf("%c ", board->cards[i][j].value + 'A');
                    break;
                case CARD_MATCHED:
                    printf("* ");
                    break;
            }
        }
        printf("\n");
    }
}

// Function to get the coordinates of a card from the user
void get_coordinates(int *row, int *col) {
    printf("Enter the row and column of the card you want to flip (e.g. 1 2): ");
    scanf("%d %d", row, col);
}

// Function to flip a card
void flip_card(Board *board, int row, int col) {
    if (board->cards[row][col].state == CARD_HIDDEN) {
        board->cards[row][col].state = CARD_SHOWN;
    }
}

// Function to check if two cards match
int cards_match(Card *card1, Card *card2) {
    return card1->value == card2->value;
}

// Function to check if the game is over
int is_game_over(Board *board) {
    for (int i = 0; i < BOARD_ROWS; i++) {
        for (int j = 0; j < BOARD_COLS; j++) {
            if (board->cards[i][j].state != CARD_MATCHED) {
                return 0;
            }
        }
    }
    return 1;
}

// Main function
int main() {
    // Initialize the game board
    Board board;
    initialize_board(&board);

    // Print the game board
    print_board(&board);

    // Main game loop
    while (!is_game_over(&board)) {
        // Get the coordinates of the first card
        int row1, col1;
        get_coordinates(&row1, &col1);

        // Flip the first card
        flip_card(&board, row1, col1);

        // Print the game board
        print_board(&board);

        // Get the coordinates of the second card
        int row2, col2;
        get_coordinates(&row2, &col2);

        // Flip the second card
        flip_card(&board, row2, col2);

        // Print the game board
        print_board(&board);

        // Check if the two cards match
        if (cards_match(&board.cards[row1][col1], &board.cards[row2][col2])) {
            // If the cards match, mark them as matched
            board.cards[row1][col1].state = CARD_MATCHED;
            board.cards[row2][col2].state = CARD_MATCHED;
        } else {
            // If the cards don't match, hide them again
            board.cards[row1][col1].state = CARD_HIDDEN;
            board.cards[row2][col2].state = CARD_HIDDEN;
        }
    }

    // Print a message to the user
    printf("Congratulations! You won the game.\n");

    return 0;
}