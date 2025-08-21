//LLAMA2-13B DATASET v1.0 Category: Table Game ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 25

// Structure to represent the game board
typedef struct {
    char grid[HEIGHT][WIDTH];
    int cursor_x, cursor_y;
} game_board;

// Function to print the game board
void print_board(game_board* board) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%c", board->grid[i][j]);
        }
        printf("\n");
    }
}

// Function to get user input and move the cursor
int move_cursor(game_board* board, char direction) {
    switch (direction) {
        case 'U':
            board->cursor_y -= 2;
            break;
        case 'D':
            board->cursor_y += 2;
            break;
        case 'L':
            board->cursor_x -= 2;
            break;
        case 'R':
            board->cursor_x += 2;
            break;
        default:
            printf("Invalid direction. Please enter a valid direction (U, D, L, or R).\n");
            return 0;
    }

    if (board->cursor_y < 0 || board->cursor_y >= HEIGHT ||
            board->cursor_x < 0 || board->cursor_x >= WIDTH) {
        printf("You have reached the edge of the board. Game over.\n");
        return 0;
    }

    return 1;
}

// Function to check if the cursor is on a frozen tile
int is_frozen(game_board* board, int x, int y) {
    if (board->grid[y][x] == 'F') {
        return 1;
    } else {
        return 0;
    }
}

// Function to thaw a frozen tile
void thaw_tile(game_board* board, int x, int y) {
    board->grid[y][x] = 'T';
}

// Function to freeze a tile
void freeze_tile(game_board* board, int x, int y) {
    board->grid[y][x] = 'F';
}

// Function to check if the game is over
int is_game_over(game_board* board) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (board->grid[i][j] != 'T') {
                return 0;
            }
        }
    }

    return 1;
}

// Main game loop
int main() {
    srand(time(NULL));

    game_board board;
    board.cursor_x = board.cursor_y = 0;

    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            board.grid[i][j] = ' ';
        }
    }

    print_board(&board);

    while (1) {
        char direction = getchar();

        if (!move_cursor(&board, direction)) {
            break;
        }

        if (is_game_over(&board)) {
            printf("Congratulations! You have thawed all the tiles. Game over.\n");
            break;
        }

        for (int i = 0; i < HEIGHT; i++) {
            for (int j = 0; j < WIDTH; j++) {
                if (is_frozen(&board, j, i)) {
                    if (rand() % 2 == 0) {
                        thaw_tile(&board, j, i);
                    } else {
                        freeze_tile(&board, j, i);
                    }
                }
            }
        }

        print_board(&board);
    }

    return 0;
}