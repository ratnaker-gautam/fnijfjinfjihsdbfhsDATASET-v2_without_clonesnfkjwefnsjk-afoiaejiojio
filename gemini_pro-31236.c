//GEMINI-pro DATASET v1.0 Category: Memory Game ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Memory card game board dimensions
#define BOARD_WIDTH  4
#define BOARD_HEIGHT 4

// Number of pairs to match
#define NUM_PAIRS    (BOARD_WIDTH * BOARD_HEIGHT) / 2

// Maximum number of moves
#define MAX_MOVES     (BOARD_WIDTH * BOARD_HEIGHT)

// Card values
typedef enum {
    CARD_BLANK = 0,
    CARD_HEART,
    CARD_DIAMOND,
    CARD_CLUB,
    CARD_SPADE
} CardValue;

// Card struct
typedef struct {
    CardValue value;
    int is_matched;
} Card;

// Game board
Card board[BOARD_WIDTH][BOARD_HEIGHT];

// Move
typedef struct {
    int x1, y1;  // Coordinates of first card
    int x2, y2;  // Coordinates of second card
} Move;

// Function to initialize the game board
void init_board() {
    // Initialize all cards to blank
    for (int i = 0; i < BOARD_WIDTH; i++) {
        for (int j = 0; j < BOARD_HEIGHT; j++) {
            board[i][j].value = CARD_BLANK;
            board[i][j].is_matched = 0;
        }
    }

    // Generate random pairs of cards
    srand(time(NULL));
    for (int i = 0; i < NUM_PAIRS; i++) {
        int x1, y1, x2, y2;

        // Generate random coordinates for first card
        x1 = rand() % BOARD_WIDTH;
        y1 = rand() % BOARD_HEIGHT;

        // Generate random coordinates for second card
        do {
            x2 = rand() % BOARD_WIDTH;
            y2 = rand() % BOARD_HEIGHT;
        } while (x1 == x2 && y1 == y2);

        // Set card values
        board[x1][y1].value = i + 1;
        board[x2][y2].value = i + 1;
    }
}

// Function to print the game board
void print_board() {
    printf("  | ");
    for (int i = 0; i < BOARD_WIDTH; i++) {
        printf("%d ", i);
    }
    printf("\n");

    for (int j = 0; j < BOARD_HEIGHT; j++) {
        printf("%d | ", j);
        for (int i = 0; i < BOARD_WIDTH; i++) {
            if (board[i][j].is_matched) {
                printf("  ");
            } else {
                printf("%c ", board[i][j].is_matched ? '♡' : '♥');
            }
        }
        printf("\n");
    }

    printf("\n");
}

// Function to get a move from the player
Move get_move() {
    Move move;

    printf("Enter the coordinates of the first card (x y): ");
    scanf("%d %d", &move.x1, &move.y1);

    printf("Enter the coordinates of the second card (x y): ");
    scanf("%d %d", &move.x2, &move.y2);

    return move;
}

// Function to check if the two cards match
int check_match(Move move) {
    return board[move.x1][move.y1].value == board[move.x2][move.y2].value;
}

// Function to update the game board
void update_board(Move move) {
    board[move.x1][move.y1].is_matched = 1;
    board[move.x2][move.y2].is_matched = 1;
}

// Function to check if the game is over
int is_game_over() {
    for (int i = 0; i < BOARD_WIDTH; i++) {
        for (int j = 0; j < BOARD_HEIGHT; j++) {
            if (!board[i][j].is_matched) {
                return 0;
            }
        }
    }

    return 1;
}

// Main function
int main() {
    // Initialize the game board
    init_board();

    // Print the game board
    print_board();

    // Get a move from the player
    Move move = get_move();

    // Check if the two cards match
    if (check_match(move)) {
        // Update the game board
        update_board(move);

        // Print the game board
        print_board();

        // Check if the game is over
        if (is_game_over()) {
            printf("Congratulations! You won the game.\n");
        }
    } else {
        printf("Sorry, the cards do not match.\n");
    }

    return 0;
}