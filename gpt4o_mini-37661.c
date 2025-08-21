//GPT-4o-mini DATASET v1.0 Category: Chess AI ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

#define SIZE 8
#define EMPTY '.'
#define WHITE 'w'
#define BLACK 'b'

typedef struct {
    char board[SIZE][SIZE];
    char turn;
} ChessGame;

void initialize_board(ChessGame *game) {
    const char initial_setup[SIZE][SIZE] = {
        {'r', 'n', 'b', 'q', 'k', 'b', 'n', 'r'},
        {'p', 'p', 'p', 'p', 'p', 'p', 'p', 'p'},
        {EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY},
        {EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY},
        {EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY},
        {EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY},
        {'P', 'P', 'P', 'P', 'P', 'P', 'P', 'P'},
        {'R', 'N', 'B', 'Q', 'K', 'B', 'N', 'R'}
    };
    memcpy(game->board, initial_setup, sizeof(initial_setup));
    game->turn = WHITE;
}

void print_board(const ChessGame *game) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            putchar(game->board[i][j]);
            putchar(' ');
        }
        putchar('\n');
    }
    printf("Turn: %s\n", game->turn == WHITE ? "White" : "Black");
}

bool is_valid_move(const ChessGame *game, int from_x, int from_y, int to_x, int to_y) {
    // Basic validation to ensure we aren't moving into the same color
    char piece = game->board[from_x][from_y];
    if (piece == EMPTY || (isupper(piece) && game->turn == BLACK) || (islower(piece) && game->turn == WHITE)) {
        return false;
    }
    // Additional rules regarding chess pieces could be added here
    return true;
}

void make_move(ChessGame *game, int from_x, int from_y, int to_x, int to_y) {
    if (is_valid_move(game, from_x, from_y, to_x, to_y)) {
        game->board[to_x][to_y] = game->board[from_x][from_y];
        game->board[from_x][from_y] = EMPTY;
        game->turn = (game->turn == WHITE) ? BLACK : WHITE;
    } else {
        printf("Invalid move!\n");
    }
}

void get_move(int *from_x, int *from_y, int *to_x, int *to_y) {
    printf("Enter your move (from_x from_y to_x to_y): ");
    scanf("%d %d %d %d", from_x, from_y, to_x, to_y);
}

void play_game() {
    ChessGame game;
    initialize_board(&game);
    
    while (true) {
        print_board(&game);
        int from_x, from_y, to_x, to_y;
        get_move(&from_x, &from_y, &to_x, &to_y);
        make_move(&game, from_x, from_y, to_x, to_y);
    }
}

int main() {
    play_game();
    return 0;
}