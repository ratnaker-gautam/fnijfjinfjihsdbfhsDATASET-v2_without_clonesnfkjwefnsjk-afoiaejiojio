//LLAMA2-13B DATASET v1.0 Category: Table Game ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 5
#define COLS 10

// Structure to represent the game board
typedef struct {
    char board[ROWS][COLS];
} game_board;

// Function to initialize the game board
void init_board(game_board *board) {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            board->board[i][j] = '-';
        }
    }
}

// Function to print the game board
void print_board(game_board *board) {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            printf("%c", board->board[i][j]);
        }
        printf("\n");
    }
}

// Function to get a random element from the game board
char get_random_element(game_board *board) {
    int row = rand() % ROWS;
    int col = rand() % COLS;
    return board->board[row][col];
}

// Function to make a move in the game
void make_move(game_board *board, int row, int col) {
    char old_element = board->board[row][col];
    board->board[row][col] = 'X';
    printf("You placed your X in position %d, %d\n", row, col);
    print_board(board);
    if (old_element == 'X') {
        printf("You won! Congratulations!\n");
    }
}

int main() {
    srand(time(NULL));
    game_board board;
    init_board(&board);

    while (1) {
        print_board(&board);

        char user_input = get_random_element(&board);
        if (user_input == 'X') {
            make_move(&board, rand() % ROWS, rand() % COLS);
        } else {
            printf("That is not a valid move. Try again.\n");
        }
    }

    return 0;
}