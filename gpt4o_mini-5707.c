//GPT-4o-mini DATASET v1.0 Category: Chess AI ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

#define BOARD_SIZE 8
#define NUM_PIECES 32

const char *piece_names = "KQRBNPkqrbnp";

typedef struct {
    char board[BOARD_SIZE][BOARD_SIZE];
} ChessBoard;

void initialize_board(ChessBoard *chess) {
    const char *initial_position =
        "rnbqkbnr"
        "pppppppp"
        "........"
        "........"
        "........"
        "........"
        "PPPPPPPP"
        "RNBQKBNR";
    
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            chess->board[i][j] = initial_position[i * BOARD_SIZE + j];
        }
    }
}

void print_board(const ChessBoard *chess) {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            putchar(chess->board[i][j]);
            putchar(' ');
        }
        putchar('\n');
    }
}

bool is_valid_move(const ChessBoard *chess, int start_row, int start_col, int end_row, int end_col) {
    char piece = chess->board[start_row][start_col];
    
    // Basic validity checks (exceeding bounds etc.)
    if (start_row < 0 || start_row >= BOARD_SIZE || end_row < 0 || end_row >= BOARD_SIZE ||
        start_col < 0 || start_col >= BOARD_SIZE || end_col < 0 || end_col >= BOARD_SIZE) {
        return false;
    }

    // Check if moving to the same square or capturing own piece
    if (start_row == end_row && start_col == end_col) {
        return false;
    }
    
    char destination_piece = chess->board[end_row][end_col];
    if ((piece >= 'A' && piece <= 'Z' && destination_piece >= 'A' && destination_piece <= 'Z') || 
        (piece >= 'a' && piece <= 'z' && destination_piece >= 'a' && destination_piece <= 'z')) {
        return false; // Cannot capture its own piece
    }

    // Further validation based on piece movement can be expanded here
    
    return true;
}

void make_move(ChessBoard *chess, int start_row, int start_col, int end_row, int end_col) {
    if (is_valid_move(chess, start_row, start_col, end_row, end_col)) {
        chess->board[end_row][end_col] = chess->board[start_row][start_col];
        chess->board[start_row][start_col] = '.';
    } else {
        printf("Invalid Move!\n");
    }
}

int main() {
    ChessBoard chess;
    initialize_board(&chess);
    
    char move[5];
    while (true) {
        print_board(&chess);
        printf("Enter your move (e.g., e2 e4) or 'exit' to quit: ");
        fgets(move, sizeof(move), stdin);
        
        if (strcmp(move, "exit\n") == 0) {
            break;
        }
        
        int start_col = move[0] - 'a';
        int start_row = BOARD_SIZE - (move[1] - '0'); 
        int end_col = move[3] - 'a';
        int end_row = BOARD_SIZE - (move[4] - '0');

        make_move(&chess, start_row, start_col, end_row, end_col);
    }
    
    return 0;
}