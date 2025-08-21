//LLAMA2-13B DATASET v1.0 Category: Terminal Based Game ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 25

// Structure to represent the game board
typedef struct {
    char grid[WIDTH][HEIGHT];
} game_board;

// Function to print the game board
void print_board(game_board* board) {
    int i, j;

    printf("   A B C D E F G H\n");
    for (i = 0; i < WIDTH; i++) {
        printf(" %c %c %c %c %c %c %c %c\n",
               'A' + i, 'B' + i, 'C' + i, 'D' + i, 'E' + i, 'F' + i, 'G' + i, 'H' + i);
    }
    printf("\n");
}

// Function to get a random coordinate on the board
void get_random_coord(game_board* board, int* x, int* y) {
    int i, j;

    // Generate a random number between 0 and 7 (width - 1)
    int x_index = rand() % WIDTH;

    // Generate a random number between 0 and 6 (height - 1)
    int y_index = rand() % HEIGHT;

    // Convert the random numbers to coordinates
    *x = 'A' + x_index;
    *y = 'A' + y_index;
}

// Function to check if a cell is empty
int is_empty(game_board* board, int x, int y) {
    return board->grid[x - 'A'][y - 'A'] == '.';
}

// Function to place an 'X' or an 'O' on the board
void place_mark(game_board* board, int x, int y, char mark) {
    board->grid[x - 'A'][y - 'A'] = mark;
}

// Function to check if the game is over
int is_game_over(game_board* board) {
    int i, j;

    for (i = 0; i < WIDTH; i++) {
        for (j = 0; j < HEIGHT; j++) {
            if (board->grid[i][j] == ' ') {
                return 0; // Not game over
            }
        }
    }

    return 1; // Game over
}

// Function to print the winner
void print_winner(game_board* board) {
    int i, j;

    for (i = 0; i < WIDTH; i++) {
        for (j = 0; j < HEIGHT; j++) {
            if (board->grid[i][j] == 'X') {
                printf("X won!%c\n", board->grid[i][j]);
                return;
            } else if (board->grid[i][j] == 'O') {
                printf("O won!%c\n", board->grid[i][j]);
                return;
            }
        }
    }

    printf("It's a draw!%c\n", board->grid[0][0]);
}

int main() {
    game_board board;
    int x, y;
    char mark;

    // Initialize the game board
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            board.grid[i][j] = '.';
        }
    }

    // Play the game
    while (1) {
        // Get a random coordinate on the board
        get_random_coord(&board, &x, &y);

        // Check if the cell is empty
        if (is_empty(&board, x, y)) {
            // Place an 'X' or an 'O' on the board
            mark = (rand() % 2) ? 'X' : 'O';
            place_mark(&board, x, y, mark);

            // Print the updated board
            print_board(&board);

            // Check if the game is over
            if (is_game_over(&board)) {
                // Print the winner
                print_winner(&board);
                break;
            }
        }
    }

    return 0;
}