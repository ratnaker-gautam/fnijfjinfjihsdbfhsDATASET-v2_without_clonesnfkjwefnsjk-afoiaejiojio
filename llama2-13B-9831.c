//LLAMA2-13B DATASET v1.0 Category: Table Game ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <stdbool.h>

#define ROWS 10
#define COLS 10
#define MAX_WORD_LENGTH 20

// Structure to store the game board
typedef struct {
    char board[ROWS][COLS];
    int turn;
} game_board_t;

// Function to print the game board
void print_board(game_board_t *board) {
    int i, j;
    printf("Game Board:\n");
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            printf("%c", board->board[i][j]);
        }
        printf("\n");
    }
}

// Function to get a word from the user
char *get_word(void) {
    int len;
    char *word = malloc(MAX_WORD_LENGTH * sizeof(char));
    printf("Enter a word: ");
    fgets(word, MAX_WORD_LENGTH, stdin);
    len = strlen(word);
    return word;
}

// Function to check if a word is valid
bool is_valid(char *word) {
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            if (word[i * COLS + j] == 0) {
                return false;
            }
        }
    }
    return true;
}

// Function to place a word on the game board
void place_word(game_board_t *board, char *word) {
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            board->board[i][j] = word[i * COLS + j];
        }
    }
}

// Function to check if a word is already on the game board
bool is_word_on_board(game_board_t *board, char *word) {
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            if (board->board[i][j] == word[i * COLS + j]) {
                return true;
            }
        }
    }
    return false;
}

// Function to determine the winner
void determine_winner(game_board_t *board) {
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            if (board->board[i][j] == 0) {
                break;
            }
        }
        if (j == COLS) {
            // Row is full, check if it's a winner
            if (is_word_on_board(board, board->board[i])) {
                printf("Row %d is a winner!\n", i + 1);
                board->turn = (board->turn + 1) % 2;
            }
        }
    }
}

int main() {
    srand(time(NULL));
    game_board_t board;
    char *word;

    // Initialize the game board
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            board.board[i][j] = ' ';
        }
    }

    // Start the game
    board.turn = 0;

    while (1) {
        // Print the current state of the game board
        print_board(&board);

        // Get a word from the user
        word = get_word();

        // Place the word on the game board
        place_word(&board, word);

        // Check if the word is valid
        if (!is_valid(word)) {
            printf("Invalid word. Please try again.\n");
            continue;
        }

        // Check if the word is already on the game board
        if (is_word_on_board(&board, word)) {
            printf("That word is already on the board. Please try again.\n");
            continue;
        }

        // Determine the winner
        determine_winner(&board);
    }

    return 0;
}