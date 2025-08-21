//GPT-4o-mini DATASET v1.0 Category: Chess AI ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 8
#define EMPTY ' '

char board[SIZE][SIZE];

void initialize_board() {
    const char *pieces = "rnbqkbnr"; // Initial pieces for a player
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (i == 0) {
                board[i][j] = pieces[j]; // black pieces
            } else if (i == 1) {
                board[i][j] = 'P'; // black pawns
            } else if (i == 6) {
                board[i][j] = 'p'; // white pawns
            } else if (i == 7) {
                board[i][j] = pieces[j] + 32; // white pieces
            } else {
                board[i][j] = EMPTY; // empty squares
            }
        }
    }
}

void print_board() {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            printf("%c ", board[i][j]);
        }
        printf("\n");
    }
}

int is_within_bounds(int row, int col) {
    return row >= 0 && row < SIZE && col >= 0 && col < SIZE;
}

int is_empty(int row, int col) {
    return board[row][col] == EMPTY;
}

void get_random_move(int *from_row, int *from_col, int *to_row, int *to_col) {
    while (1) {
        *from_row = rand() % SIZE;
        *from_col = rand() % SIZE;
        if (is_within_bounds(*from_row, *from_col) && !is_empty(*from_row, *from_col)) {
            *to_row = rand() % SIZE;
            *to_col = rand() % SIZE;
            if (is_within_bounds(*to_row, *to_col)) {
                break;
            }
        }
    }
}

void move_piece(int from_row, int from_col, int to_row, int to_col) {
    board[to_row][to_col] = board[from_row][from_col];
    board[from_row][from_col] = EMPTY;
}

int main() {
    srand(time(0)); // Seed for random moves
    initialize_board();
    printf("Initial Chess Board:\n");
    print_board();

    for (int turns = 0; turns < 10; turns++) {
        int from_row, from_col, to_row, to_col;

        // AI makes random moves
        get_random_move(&from_row, &from_col, &to_row, &to_col);
        printf("AI is attempting to move from (%d, %d) to (%d, %d):\n", from_row, from_col, to_row, to_col);
        
        if (is_within_bounds(from_row, from_col) && is_within_bounds(to_row, to_col)) {
            // Make the move
            move_piece(from_row, from_col, to_row, to_col);
            print_board();
        } else {
            printf("Move is out of bounds or illegal - skipping!\n");
        }
    }
    
    return 0;
}