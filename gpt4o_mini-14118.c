//GPT-4o-mini DATASET v1.0 Category: Chess engine ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define SIZE 8

typedef struct {
    char board[SIZE][SIZE];
    char player;
} ChessGame;

void initialize_board(ChessGame *game) {
    const char *initial_setup[SIZE] = {
        "rnbqkbnr", 
        "pppppppp", 
        "        ", 
        "        ", 
        "        ", 
        "        ", 
        "PPPPPPPP", 
        "RNBQKBNR"
    };

    for (int i = 0; i < SIZE; i++) {
        strncpy(game->board[i], initial_setup[i], SIZE);
    }
    game->player = 'w'; // white starts
}

void print_board(const ChessGame *game) {
    printf("  a b c d e f g h\n");
    for (int row = 0; row < SIZE; row++) {
        printf("%d ", SIZE - row);
        for (int col = 0; col < SIZE; col++) {
            printf("%c ", game->board[row][col] == ' ' ? '.' : game->board[row][col]);
        }
        printf("\n");
    }
    printf("\n");
}

bool is_valid_move(const ChessGame *game, const char *move) {
    // Placeholder for move validation logic
    return true; // Simply returns true for the sake of this example
}

void make_move(ChessGame *game, const char *move) {
    // Basic move mechanics (placeholder) to parse move
    int start_row = SIZE - (move[1] - '0');
    int start_col = move[0] - 'a';
    int end_row = SIZE - (move[4] - '0');
    int end_col = move[3] - 'a';

    game->board[end_row][end_col] = game->board[start_row][start_col];
    game->board[start_row][start_col] = ' ';
    game->player = (game->player == 'w') ? 'b' : 'w';
}

void play_game() {
    ChessGame game;
    initialize_board(&game);
    char move[6];

    printf("Welcome to Chess!\n");
    
    while (true) {
        print_board(&game);
        printf("%c, enter your move (e.g., e2 e4) or 'q' to quit: ", game.player);
        fgets(move, sizeof(move), stdin);
        
        if (strcmp(move, "q\n") == 0) {
            printf("Quitting game.\n");
            break;
        }

        if (is_valid_move(&game, move)) {
            make_move(&game, move);
            printf("Move made: %s\n", move);
        } else {
            printf("Invalid move, try again.\n");
        }
    }
}

int main() {
    play_game();
    return 0;
}