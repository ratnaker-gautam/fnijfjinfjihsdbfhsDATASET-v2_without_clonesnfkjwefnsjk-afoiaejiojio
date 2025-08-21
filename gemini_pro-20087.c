//GEMINI-pro DATASET v1.0 Category: Memory Game ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BOARD_SIZE 4
#define NUM_PAIRS 8

// A card represents a single square on the game board.
typedef struct card {
    int value;        // The value of the card (0-7)
    int is_flipped;   // Whether the card is currently flipped face up
    int is_matched;   // Whether the card has been matched with its pair
} card;

// The game board is a 2D array of cards.
card board[BOARD_SIZE][BOARD_SIZE];

// A move represents a player's choice of two cards to flip.
typedef struct move {
    int row1, col1;    // The row and column of the first card
    int row2, col2;    // The row and column of the second card
} move;

// Function to initialize the game board with a random arrangement of cards.
void initialize_board() {
    // Create an array of values (0-7) and shuffle it.
    int values[NUM_PAIRS * 2];
    for (int i = 0; i < NUM_PAIRS * 2; i++) {
        values[i] = i / 2;
    }
    for (int i = 0; i < NUM_PAIRS * 2; i++) {
        int j = rand() % (NUM_PAIRS * 2);
        int tmp = values[i];
        values[i] = values[j];
        values[j] = tmp;
    }

    // Place the values on the game board.
    int index = 0;
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            board[i][j].value = values[index];
            board[i][j].is_flipped = 0;
            board[i][j].is_matched = 0;
            index++;
        }
    }
}

// Function to print the game board to the console.
void print_board() {
    printf("  ");
    for (int i = 0; i < BOARD_SIZE; i++) {
        printf("%d ", i);
    }
    printf("\n");
    for (int i = 0; i < BOARD_SIZE; i++) {
        printf("%d ", i);
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (board[i][j].is_flipped) {
                printf("%d ", board[i][j].value);
            } else {
                printf("X ");
            }
        }
        printf("\n");
    }
}

// Function to get a valid move from the player.
move get_move() {
    move m;
    while (1) {
        printf("Enter the row and column of the first card (e.g. 0 0): ");
        scanf("%d %d", &m.row1, &m.col1);
        printf("Enter the row and column of the second card (e.g. 1 1): ");
        scanf("%d %d", &m.row2, &m.col2);

        // Check if the move is valid.
        if (m.row1 < 0 || m.row1 >= BOARD_SIZE || m.col1 < 0 || m.col1 >= BOARD_SIZE ||
            m.row2 < 0 || m.row2 >= BOARD_SIZE || m.col2 < 0 || m.col2 >= BOARD_SIZE ||
            board[m.row1][m.col1].is_matched || board[m.row2][m.col2].is_matched) {
            printf("Invalid move. Please try again.\n");
        } else {
            break;
        }
    }
    return m;
}

// Function to check if two cards match.
int cards_match(card c1, card c2) {
    return c1.value == c2.value;
}

// Function to handle a player's move.
void handle_move(move m) {
    // Flip the cards face up.
    board[m.row1][m.col1].is_flipped = 1;
    board[m.row2][m.col2].is_flipped = 1;

    // Check if the cards match.
    if (cards_match(board[m.row1][m.col1], board[m.row2][m.col2])) {
        // The cards match. Mark them as matched.
        board[m.row1][m.col1].is_matched = 1;
        board[m.row2][m.col2].is_matched = 1;
    } else {
        // The cards do not match. Flip them back face down.
        board[m.row1][m.col1].is_flipped = 0;
        board[m.row2][m.col2].is_flipped = 0;
    }
}

// Function to check if the game is over.
int is_game_over() {
    // Check if all cards are matched.
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (!board[i][j].is_matched) {
                return 0;
            }
        }
    }
    return 1;
}

// Main game loop.
int main() {
    // Initialize the random number generator.
    srand(time(NULL));

    // Initialize the game board.
    initialize_board();

    // Print the game board to the console.
    print_board();

    // Main game loop.
    while (!is_game_over()) {
        // Get a valid move from the player.
        move m = get_move();

        // Handle the move.
        handle_move(m);

        // Print the game board to the console.
        print_board();
    }

    // The game is over. Print a message to the console.
    printf("Congratulations! You won the game.\n");

    return 0;
}