//GPT-4o-mini DATASET v1.0 Category: Chess engine ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define BOARD_SIZE 8

typedef enum { EMPTY, PAWN, KNIGHT, BISHOP, ROOK, QUEEN, KING } PieceType;
typedef enum { WHITE, BLACK } PlayerColor;

typedef struct {
    PieceType type;
    PlayerColor color;
} Piece;

typedef struct {
    Piece *board[BOARD_SIZE][BOARD_SIZE];
} ChessBoard;

void init_board(ChessBoard *board);
void print_board(ChessBoard *board);
bool move_piece(ChessBoard *board, int start_row, int start_col, int end_row, int end_col);
bool is_valid_move(ChessBoard *board, int start_row, int start_col, int end_row, int end_col);
bool is_under_attack(ChessBoard *board, PlayerColor color);

int main() {
    ChessBoard board;
    init_board(&board);
    print_board(&board);

    char input[100];
    while (true) {
        printf("Enter your move (e.g., e2 e4): ");
        fgets(input, sizeof(input), stdin);
        int start_row = 8 - (input[1] - '0');
        int start_col = input[0] - 'a';
        int end_row = 8 - (input[4] - '0');
        int end_col = input[3] - 'a';

        if (move_piece(&board, start_row, start_col, end_row, end_col)) {
            print_board(&board);
        } else {
            printf("Invalid move, try again.\n");
        }
    }

    return 0;
}

void init_board(ChessBoard *board) {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            board->board[i][j] = NULL;
        }
    }

    for (int j = 0; j < BOARD_SIZE; j++) {
        board->board[1][j] = malloc(sizeof(Piece));
        board->board[1][j]->type = PAWN;
        board->board[1][j]->color = WHITE;

        board->board[6][j] = malloc(sizeof(Piece));
        board->board[6][j]->type = PAWN;
        board->board[6][j]->color = BLACK;
    }

    board->board[0][0] = malloc(sizeof(Piece)); board->board[0][0]->type = ROOK; board->board[0][0]->color = WHITE;
    board->board[0][1] = malloc(sizeof(Piece)); board->board[0][1]->type = KNIGHT; board->board[0][1]->color = WHITE;
    board->board[0][2] = malloc(sizeof(Piece)); board->board[0][2]->type = BISHOP; board->board[0][2]->color = WHITE;
    board->board[0][3] = malloc(sizeof(Piece)); board->board[0][3]->type = QUEEN; board->board[0][3]->color = WHITE;
    board->board[0][4] = malloc(sizeof(Piece)); board->board[0][4]->type = KING; board->board[0][4]->color = WHITE;
    board->board[0][5] = malloc(sizeof(Piece)); board->board[0][5]->type = BISHOP; board->board[0][5]->color = WHITE;
    board->board[0][6] = malloc(sizeof(Piece)); board->board[0][6]->type = KNIGHT; board->board[0][6]->color = WHITE;
    board->board[0][7] = malloc(sizeof(Piece)); board->board[0][7]->type = ROOK; board->board[0][7]->color = WHITE;

    board->board[7][0] = malloc(sizeof(Piece)); board->board[7][0]->type = ROOK; board->board[7][0]->color = BLACK;
    board->board[7][1] = malloc(sizeof(Piece)); board->board[7][1]->type = KNIGHT; board->board[7][1]->color = BLACK;
    board->board[7][2] = malloc(sizeof(Piece)); board->board[7][2]->type = BISHOP; board->board[7][2]->color = BLACK;
    board->board[7][3] = malloc(sizeof(Piece)); board->board[7][3]->type = QUEEN; board->board[7][3]->color = BLACK;
    board->board[7][4] = malloc(sizeof(Piece)); board->board[7][4]->type = KING; board->board[7][4]->color = BLACK;
    board->board[7][5] = malloc(sizeof(Piece)); board->board[7][5]->type = BISHOP; board->board[7][5]->color = BLACK;
    board->board[7][6] = malloc(sizeof(Piece)); board->board[7][6]->type = KNIGHT; board->board[7][6]->color = BLACK;
    board->board[7][7] = malloc(sizeof(Piece)); board->board[7][7]->type = ROOK; board->board[7][7]->color = BLACK;
}

void print_board(ChessBoard *board) {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (board->board[i][j]) {
                char piece_char;
                switch (board->board[i][j]->type) {
                    case PAWN: piece_char = 'P'; break;
                    case KNIGHT: piece_char = 'N'; break;
                    case BISHOP: piece_char = 'B'; break;
                    case ROOK: piece_char = 'R'; break;
                    case QUEEN: piece_char = 'Q'; break;
                    case KING: piece_char = 'K'; break;
                    default: piece_char = '.'; break;
                }
                printf("%c", board->board[i][j]->color == WHITE ? piece_char : piece_char + 32);
            } else {
                printf(".");
            }
            printf(" ");
        }
        printf("\n");
    }
}

bool move_piece(ChessBoard *board, int start_row, int start_col, int end_row, int end_col) {
    if (is_valid_move(board, start_row, start_col, end_row, end_col)) {
        board->board[end_row][end_col] = board->board[start_row][start_col];
        board->board[start_row][start_col] = NULL;
        return true;
    }
    return false;
}

bool is_valid_move(ChessBoard *board, int start_row, int start_col, int end_row, int end_col) {
    // A very simplified movement validation
    if (start_row < 0 || start_row >= BOARD_SIZE || start_col < 0 || start_col >= BOARD_SIZE ||
        end_row < 0 || end_row >= BOARD_SIZE || end_col < 0 || end_col >= BOARD_SIZE) {
        return false;
    }
    
    Piece *moving_piece = board->board[start_row][start_col];
    if (!moving_piece || moving_piece->color == board->board[end_row][end_col]->color) {
        return false; // No piece or trying to move to own piece
    }
    
    int row_diff = end_row - start_row;
    int col_diff = end_col - start_col;

    // Basic movement rules
    switch (moving_piece->type) {
        case PAWN:
            if (moving_piece->color == WHITE && row_diff == -1 && col_diff == 0) return true; // Move forward one
            if (moving_piece->color == BLACK && row_diff == 1 && col_diff == 0) return true; // Move forward one
            if (moving_piece->color == WHITE && row_diff == -1 && abs(col_diff) == 1 && board->board[end_row][end_col]) return true; // Capture
            if (moving_piece->color == BLACK && row_diff == 1 && abs(col_diff) == 1 && board->board[end_row][end_col]) return true; // Capture
            break;
        case KNIGHT:
            if ((abs(row_diff) == 2 && abs(col_diff) == 1) || (abs(row_diff) == 1 && abs(col_diff) == 2)) return true; // "L" shape
            break;
        case BISHOP:
            if (abs(row_diff) == abs(col_diff)) return true; // Diagonal move
            break;
        case ROOK:
            if (row_diff == 0 || col_diff == 0) return true; // Straight move
            break;
        case QUEEN:
            if (row_diff == 0 || col_diff == 0 || abs(row_diff) == abs(col_diff)) return true; // Any direction
            break;
        case KING:
            if (abs(row_diff) <= 1 && abs(col_diff) <= 1) return true; // One square in any direction
            break;
    }

    return false;
}