//GPT-4o-mini DATASET v1.0 Category: Chess engine ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define BOARD_SIZE 8

typedef struct {
    char board[BOARD_SIZE][BOARD_SIZE];
    bool white_to_move;
} ChessGame;

void initialize_board(ChessGame *game) {
    const char *initial_position[BOARD_SIZE] = {
        "rnbqkbnr",
        "pppppppp",
        "        ",
        "        ",
        "        ",
        "        ",
        "PPPPPPPP",
        "RNBQKBNR"
    };
    
    memcpy(game->board, initial_position, sizeof(game->board));
    game->white_to_move = true;
}

void print_board(const ChessGame *game) {
    for (int i = BOARD_SIZE - 1; i >= 0; --i) {
        printf("%d  ", i + 1);
        for (int j = 0; j < BOARD_SIZE; ++j) {
            printf("%c ", game->board[i][j] == ' ' ? '.' : game->board[i][j]);
        }
        printf("\n");
    }
    printf("   a b c d e f g h\n");
}

bool is_valid_move(const ChessGame *game, int start_row, int start_col, int end_row, int end_col) {
    char piece = game->board[start_row][start_col];

    if (piece == ' ') return false; // No piece at start position
    
    if ((piece >= 'A' && piece <= 'Z' && !game->white_to_move) ||
        (piece >= 'a' && piece <= 'z' && game->white_to_move)) {
        return false; // Wrong player turn
    }

    // Simplified movement logic for demonstration purposes
    if (piece == 'P') return start_col == end_col && start_row + 1 == end_row; // Pawn movement
    if (piece == 'p') return start_col == end_col && start_row - 1 == end_row; // Pawn movement
    if (piece == 'R' || piece == 'r') return start_row == end_row || start_col == end_col; // Rook movement

    return false; // Other pieces are not implemented
}

void make_move(ChessGame *game, int start_row, int start_col, int end_row, int end_col) {
    if (is_valid_move(game, start_row, start_col, end_row, end_col)) {
        game->board[end_row][end_col] = game->board[start_row][start_col];
        game->board[start_row][start_col] = ' ';
        game->white_to_move = !game->white_to_move; // Switch turn
    } else {
        printf("Invalid move.\n");
    }
}

int convert_position_to_index(const char *position, int *row, int *col) {
    if (strlen(position) != 2) return 0; // Invalid position length
    
    *col = position[0] - 'a';
    *row = position[1] - '1';
    
    return (*col >= 0 && *col < BOARD_SIZE && *row >= 0 && *row < BOARD_SIZE) ? 1 : 0;
}

int main() {
    ChessGame game;
    initialize_board(&game);
    
    char start_pos[3], end_pos[3];
    
    while (true) {
        print_board(&game);
        printf("Enter your move (e.g., e2 e4): ");
        scanf("%s %s", start_pos, end_pos);
        
        int start_row, start_col, end_row, end_col;
        
        if (!convert_position_to_index(start_pos, &start_row, &start_col) || 
            !convert_position_to_index(end_pos, &end_row, &end_col)) {
            printf("Incorrect position format. Try again.\n");
            continue;
        }
        
        make_move(&game, start_row, start_col, end_row, end_col);
    }

    return 0;
}