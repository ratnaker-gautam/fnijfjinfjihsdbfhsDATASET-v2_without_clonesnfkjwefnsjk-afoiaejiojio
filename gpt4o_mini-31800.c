//GPT-4o-mini DATASET v1.0 Category: Chess engine ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define R 8
#define C 8
#define MAX_MOVES 64

typedef enum { KING, QUEEN, ROOK, BISHOP, KNIGHT, PAWN, NONE } PieceType;
typedef enum { WHITE, BLACK } Color;

typedef struct {
    PieceType type;
    Color color;
} Piece;

typedef struct {
    Piece board[R][C];
    Color turn;
} GameState;

void init_board(GameState *state);
void print_board(GameState *state);
void move_piece(GameState *state, int from_row, int from_col, int to_row, int to_col);
int is_valid_move(GameState *state, int from_row, int from_col, int to_row, int to_col);
void switch_turn(GameState *state);
void parse_input(GameState *state);

int main() {
    GameState game;
    init_board(&game);
    
    while (1) {
        print_board(&game);
        parse_input(&game);
    }
    return 0;
}

void init_board(GameState *state) {
    memset(state->board, 0, sizeof(state->board));
    state->turn = WHITE;

    // Place pieces on the board for White
    state->board[0][0] = (Piece){ROOK, WHITE}; state->board[0][1] = (Piece){KNIGHT, WHITE};
    state->board[0][2] = (Piece){BISHOP, WHITE}; state->board[0][3] = (Piece){QUEEN, WHITE};
    state->board[0][4] = (Piece){KING, WHITE}; state->board[0][5] = (Piece){BISHOP, WHITE};
    state->board[0][6] = (Piece){KNIGHT, WHITE}; state->board[0][7] = (Piece){ROOK, WHITE};
    for (int i = 0; i < C; i++) {
        state->board[1][i] = (Piece){PAWN, WHITE};
    }
    
    // Place pieces on the board for Black
    state->board[7][0] = (Piece){ROOK, BLACK}; state->board[7][1] = (Piece){KNIGHT, BLACK};
    state->board[7][2] = (Piece){BISHOP, BLACK}; state->board[7][3] = (Piece){QUEEN, BLACK};
    state->board[7][4] = (Piece){KING, BLACK}; state->board[7][5] = (Piece){BISHOP, BLACK};
    state->board[7][6] = (Piece){KNIGHT, BLACK}; state->board[7][7] = (Piece){ROOK, BLACK};
    for (int i = 0; i < C; i++) {
        state->board[6][i] = (Piece){PAWN, BLACK};
    }
}

void print_board(GameState *state) {
    printf("\n  a b c d e f g h\n");
    for (int r = R - 1; r >= 0; r--) {
        printf("%d ", r + 1);
        for (int c = 0; c < C; c++) {
            Piece piece = state->board[r][c];
            char symbol = '.';
            if (piece.color == WHITE) {
                switch (piece.type) {
                    case KING: symbol = 'K'; break;
                    case QUEEN: symbol = 'Q'; break;
                    case ROOK: symbol = 'R'; break;
                    case BISHOP: symbol = 'B'; break;
                    case KNIGHT: symbol = 'N'; break;
                    case PAWN: symbol = 'P'; break;
                    default: break;
                }
            } else if (piece.color == BLACK) {
                switch (piece.type) {
                    case KING: symbol = 'k'; break;
                    case QUEEN: symbol = 'q'; break;
                    case ROOK: symbol = 'r'; break;
                    case BISHOP: symbol = 'b'; break;
                    case KNIGHT: symbol = 'n'; break;
                    case PAWN: symbol = 'p'; break;
                    default: break;
                }
            }
            printf("%c ", symbol);
        }
        printf("%d\n", r + 1);
    }
    printf("  a b c d e f g h\n");
    printf("Turn: %s\n", (state->turn == WHITE ? "White" : "Black"));
}

int is_valid_move(GameState *state, int from_row, int from_col, int to_row, int to_col) {
    Piece piece = state->board[from_row][from_col];
    
    // Basic validation logic
    if (piece.color != state->turn) return 0; // Not the player's turn
    if (to_row < 0 || to_row >= R || to_col < 0 || to_col >= C) return 0; // Out of bounds
    if (state->board[to_row][to_col].color == piece.color) return 0; // Can't capture own piece
    
    // Further validations can be added based on piece type here...
    return 1; // This function is simplified; real game rules need to be applied
}

void move_piece(GameState *state, int from_row, int from_col, int to_row, int to_col) {
    if (is_valid_move(state, from_row, from_col, to_row, to_col)) {
        state->board[to_row][to_col] = state->board[from_row][from_col];
        state->board[from_row][from_col] = (Piece){NONE, WHITE}; // Empty out the old position
        switch_turn(state);
    } else {
        printf("Invalid Move!\n");
    }
}

void switch_turn(GameState *state) {
    state->turn = (state->turn == WHITE ? BLACK : WHITE);
}

void parse_input(GameState *state) {
    char move[5];
    printf("Enter move (e.g., e2 e4): ");
    fgets(move, sizeof(move), stdin);
    
    int from_col = move[0] - 'a'; // Convert 'a'-'h' to 0-7
    int from_row = move[1] - '1'; // Convert '1'-'8' to 0-7
    int to_col = move[3] - 'a';
    int to_row = move[4] - '1';
    
    move_piece(state, from_row, from_col, to_row, to_col);
}