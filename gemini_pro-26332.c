//GEMINI-pro DATASET v1.0 Category: Memory Game ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Game board dimensions
#define BOARD_WIDTH 4
#define BOARD_HEIGHT 4

// Number of cards to match
#define NUM_PAIRS 8

// Card states
enum card_state {
    FACE_DOWN,
    FACE_UP,
    MATCHED
};

// Card structure
struct card {
    int value;
    enum card_state state;
};

// Game board
struct card board[BOARD_WIDTH][BOARD_HEIGHT];

// Initialize the game board
void init_board() {
    // Generate a random permutation of values from 0 to NUM_PAIRS-1
    int values[NUM_PAIRS * 2];
    for (int i = 0; i < NUM_PAIRS * 2; i++) {
        values[i] = i % NUM_PAIRS;
    }
    for (int i = 0; i < NUM_PAIRS * 2; i++) {
        int j = rand() % (NUM_PAIRS * 2);
        int temp = values[i];
        values[i] = values[j];
        values[j] = temp;
    }

    // Place the values on the board
    int index = 0;
    for (int i = 0; i < BOARD_WIDTH; i++) {
        for (int j = 0; j < BOARD_HEIGHT; j++) {
            board[i][j].value = values[index++];
            board[i][j].state = FACE_DOWN;
        }
    }
}

// Print the game board
void print_board() {
    printf(" ");
    for (int i = 0; i < BOARD_WIDTH; i++) {
        printf(" %d", i);
    }
    printf("\n");
    for (int i = 0; i < BOARD_HEIGHT; i++) {
        printf("%d", i);
        for (int j = 0; j < BOARD_WIDTH; j++) {
            switch (board[i][j].state) {
                case FACE_DOWN:
                    printf(" [ ]");
                    break;
                case FACE_UP:
                    printf(" [%d]", board[i][j].value);
                    break;
                case MATCHED:
                    printf("   ");
                    break;
            }
        }
        printf("\n");
    }
}

// Get the user's input
void get_input(int *row, int *col) {
    printf("Enter the row and column of the card you want to flip: ");
    scanf("%d %d", row, col);
}

// Flip a card
void flip_card(int row, int col) {
    if (board[row][col].state == FACE_DOWN) {
        board[row][col].state = FACE_UP;
    }
}

// Check if two cards match
int cards_match(int row1, int col1, int row2, int col2) {
    return board[row1][col1].value == board[row2][col2].value;
}

// Check if all cards have been matched
int all_cards_matched() {
    for (int i = 0; i < BOARD_WIDTH; i++) {
        for (int j = 0; j < BOARD_HEIGHT; j++) {
            if (board[i][j].state != MATCHED) {
                return 0;
            }
        }
    }
    return 1;
}

// Main game loop
int main() {
    srand(time(NULL));
    init_board();

    int moves = 0;
    int first_row, first_col, second_row, second_col;
    int matched_count = 0;

    while (!all_cards_matched()) {
        print_board();

        get_input(&first_row, &first_col);
        flip_card(first_row, first_col);

        get_input(&second_row, &second_col);
        flip_card(second_row, second_col);

        if (cards_match(first_row, first_col, second_row, second_col)) {
            board[first_row][first_col].state = MATCHED;
            board[second_row][second_col].state = MATCHED;
            matched_count += 2;
        } else {
            board[first_row][first_col].state = FACE_DOWN;
            board[second_row][second_col].state = FACE_DOWN;
        }

        moves++;
    }

    print_board();
    printf("Congratulations! You matched all the cards in %d moves.\n", moves);

    return 0;
}