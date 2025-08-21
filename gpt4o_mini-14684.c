//GPT-4o-mini DATASET v1.0 Category: Chess engine ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define BOARD_SIZE 8
#define MAX_MOVES 256

typedef struct {
    char board[BOARD_SIZE][BOARD_SIZE];
} ChessBoard;

typedef struct {
    char *moves[MAX_MOVES];
    int count;
} MoveList;

void initialize_board(ChessBoard *chessBoard) {
    const char *initial_rows[8] = {
        "rnbqkbnr", 
        "pppppppp", 
        "........", 
        "........", 
        "........", 
        "........", 
        "PPPPPPPP", 
        "RNBQKBNR"
    };
    
    for (int i = 0; i < BOARD_SIZE; i++) {
        strcpy(chessBoard->board[i], initial_rows[i]);
    }
}

void print_board(ChessBoard *chessBoard) {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            printf("%c ", chessBoard->board[i][j]);
        }
        printf("\n");
    }
}

bool is_move_valid(ChessBoard *chessBoard, int from_row, int from_col, int to_row, int to_col) {
    // Basic validation: check if both squares are within the board limits
    if (from_row < 0 || from_row >= BOARD_SIZE || from_col < 0 || from_col >= BOARD_SIZE ||
        to_row < 0 || to_row >= BOARD_SIZE || to_col < 0 || to_col >= BOARD_SIZE) {
        return false;
    }
    
    // Check if the destination square is not occupied by the player's own piece
    char piece = chessBoard->board[from_row][from_col];
    if ((piece >= 'A' && piece <= 'Z' && chessBoard->board[to_row][to_col] >= 'A' && chessBoard->board[to_row][to_col] <= 'Z') ||
        (piece >= 'a' && piece <= 'z' && chessBoard->board[to_row][to_col] >= 'a' && chessBoard->board[to_row][to_col] <= 'z')) {
        return false;
    }

    // Movement could be validated further for specific piece types, but omitted for brevity
    return true;
}

void move_piece(ChessBoard *chessBoard, int from_row, int from_col, int to_row, int to_col) {
    if (is_move_valid(chessBoard, from_row, from_col, to_row, to_col)) {
        chessBoard->board[to_row][to_col] = chessBoard->board[from_row][from_col];
        chessBoard->board[from_row][from_col] = '.';
    }
}

void create_move_list(ChessBoard *chessBoard, MoveList *moveList, char piece) {
    const int directions[8][2] = {{1, 0}, {-1, 0}, {0, 1}, {0, -1}, {1, 1}, {1, -1}, {-1, 1}, {-1, -1}};
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (chessBoard->board[i][j] == piece) {
                for (int d = 0; d < 8; d++) {
                    int new_row = i + directions[d][0];
                    int new_col = j + directions[d][1];
                    if (is_move_valid(chessBoard, i, j, new_row, new_col)) {
                        char *move = malloc(10);
                        sprintf(move, "%c%d-%c%d", 'a' + j, 8 - i, 'a' + new_col, 8 - new_row);
                        moveList->moves[moveList->count++] = move;
                    }
                }
            }
        }
    }
}

void free_move_list(MoveList *moveList) {
    for (int i = 0; i < moveList->count; i++) {
        free(moveList->moves[i]);
    }
    moveList->count = 0;
}

int main() {
    ChessBoard chessBoard;
    MoveList moveList;
    moveList.count = 0;

    initialize_board(&chessBoard);
    
    printf("Initial Chess Board:\n");
    print_board(&chessBoard);
    
    // Simulate moving a piece and generating possible moves
    move_piece(&chessBoard, 6, 4, 5, 4); // Move pawn from e2 to e4
    printf("\nAfter moving pawn from e2 to e4:\n");
    print_board(&chessBoard);

    create_move_list(&chessBoard, &moveList, 'P'); // Create move list for white pawns
    printf("\nPossible moves for white pawns:\n");
    for (int i = 0; i < moveList.count; i++) {
        printf("%s\n", moveList.moves[i]);
    }
    free_move_list(&moveList);
    
    return 0;
}