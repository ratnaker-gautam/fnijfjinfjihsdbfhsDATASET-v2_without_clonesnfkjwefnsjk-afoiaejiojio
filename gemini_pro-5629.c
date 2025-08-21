//GEMINI-pro DATASET v1.0 Category: Table Game ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 6
#define COLS 7

enum Player {RED, YELLOW};
typedef enum Player Player;

struct Move {
    int row;
    int col;
};
typedef struct Move Move;

struct Board {
    char grid[ROWS][COLS];
};
typedef struct Board Board;

void init_board(Board *b) {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            b->grid[i][j] = ' ';
        }
    }
}

void print_board(Board *b) {
    printf("  ");
    for (int j = 0; j < COLS; j++) {
        printf("%d ", j + 1);
    }
    printf("\n");

    for (int i = 0; i < ROWS; i++) {
        printf("%d ", i + 1);
        for (int j = 0; j < COLS; j++) {
            printf("|%c", b->grid[i][j]);
        }
        printf("|\n");
    }
}

int check_winner(Board *b, Player player) {
    char symbol = player == RED ? 'X' : 'O';

    // Check rows
    for (int i = 0; i < ROWS; i++) {
        int count = 0;
        for (int j = 0; j < COLS; j++) {
            if (b->grid[i][j] == symbol) {
                count++;
            } else {
                count = 0;
            }
            if (count >= 4) {
                return 1;
            }
        }
    }

    // Check columns
    for (int j = 0; j < COLS; j++) {
        int count = 0;
        for (int i = 0; i < ROWS; i++) {
            if (b->grid[i][j] == symbol) {
                count++;
            } else {
                count = 0;
            }
            if (count >= 4) {
                return 1;
            }
        }
    }

    // Check diagonals
    for (int i = 0; i < ROWS - 3; i++) {
        for (int j = 0; j < COLS - 3; j++) {
            int count = 0;
            for (int k = 0; k < 4; k++) {
                if (b->grid[i + k][j + k] == symbol) {
                    count++;
                }
            }
            if (count >= 4) {
                return 1;
            }
        }
    }

    for (int i = 0; i < ROWS - 3; i++) {
        for (int j = 3; j < COLS; j++) {
            int count = 0;
            for (int k = 0; k < 4; k++) {
                if (b->grid[i + k][j - k] == symbol) {
                    count++;
                }
            }
            if (count >= 4) {
                return 1;
            }
        }
    }

    return 0;
}

int make_move(Board *b, Player player, Move move) {
    if (move.row < 0 || move.row >= ROWS || move.col < 0 || move.col >= COLS) {
        return -1;
    }

    char symbol = player == RED ? 'X' : 'O';

    for (int i = ROWS - 1; i >= 0; i--) {
        if (b->grid[i][move.col] == ' ') {
            b->grid[i][move.col] = symbol;
            return 0;
        }
    }

    return -1;
}

int main() {
    Board board;
    Player player = RED;
    int winner = 0;

    init_board(&board);

    while (!winner) {
        print_board(&board);

        Move move;
        printf("Player %s, enter your move (row, col): ", player == RED ? "RED" : "YELLOW");
        scanf("%d %d", &move.row, &move.col);

        if (make_move(&board, player, move) == -1) {
            printf("Invalid move. Try again.\n");
            continue;
        }

        winner = check_winner(&board, player);
        player = player == RED ? YELLOW : RED;
    }

    print_board(&board);
    printf("Player %s wins!\n", player == RED ? "RED" : "YELLOW");

    return 0;
}