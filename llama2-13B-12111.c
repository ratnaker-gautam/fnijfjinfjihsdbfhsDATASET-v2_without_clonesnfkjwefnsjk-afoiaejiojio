//LLAMA2-13B DATASET v1.0 Category: Table Game ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define ROWS 10
#define COLS 10
#define SQUARE_SIZE 50

// Structure to store the game board
typedef struct {
    char board[ROWS][COLS];
    int turn;
} game_board;

// Function to print the game board
void print_board(game_board *board) {
    int i, j;

    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            printf("%c", board->board[i][j]);
        }
        printf("\n");
    }
}

// Function to get a random square
int get_random_square(game_board *board) {
    int i, j;
    int square = 0;

    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            if (board->board[i][j] == ' ') {
                square = i * COLS + j;
                break;
            }
        }
        if (square != 0) {
            break;
        }
    }

    return square;
}

// Function to place a mark on a square
void place_mark(game_board *board, int square) {
    board->board[square / COLS][square % COLS] = 'X';
}

// Function to check if a square is won
int check_win(game_board *board, int square) {
    int i, j;
    int count = 0;

    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            if (board->board[i][j] == 'X') {
                count++;
                if (count == COLS) {
                    return square;
                }
            }
        }
    }

    return 0;
}

// Function to play the game
void play_game(game_board *board) {
    int square;
    int turn = 0;

    do {
        square = get_random_square(board);
        place_mark(board, square);
        turn++;
    } while (check_win(board, square) == 0);

    printf("Game Over! Player %c won.\n", turn % 2 == 0 ? 'X' : 'O');
}

int main() {
    game_board board;

    // Initialize the game board
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            board.board[i][j] = ' ';
        }
    }

    // Start the game
    play_game(&board);

    return 0;
}