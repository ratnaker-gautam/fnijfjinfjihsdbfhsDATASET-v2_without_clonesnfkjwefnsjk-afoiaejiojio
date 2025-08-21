//GPT-4o-mini DATASET v1.0 Category: Chess AI ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

#define BOARD_SIZE 8
#define INFINITY 10000

typedef enum { EMPTY, PAWN, KNIGHT, BISHOP, ROOK, QUEEN, KING } PieceType;
typedef enum { WHITE, BLACK } Color;

typedef struct {
    PieceType type;
    Color color;
} Piece;

typedef struct {
    Piece board[BOARD_SIZE][BOARD_SIZE];
} ChessBoard;

void initialize_board(ChessBoard *board) {
    memset(board, 0, sizeof(ChessBoard));
    // Place default pieces for white and black
    for (int i = 0; i < BOARD_SIZE; i++) {
        board->board[1][i].type = PAWN; board->board[1][i].color = WHITE;
        board->board[6][i].type = PAWN; board->board[6][i].color = BLACK;
    }
    board->board[0][0] = (Piece){ROOK, WHITE}; board->board[0][7] = (Piece){ROOK, WHITE};
    board->board[0][1] = (Piece){KNIGHT, WHITE}; board->board[0][6] = (Piece){KNIGHT, WHITE};
    board->board[0][2] = (Piece){BISHOP, WHITE}; board->board[0][5] = (Piece){BISHOP, WHITE};
    board->board[0][3] = (Piece){QUEEN, WHITE}; board->board[0][4] = (Piece){KING, WHITE};

    board->board[7][0] = (Piece){ROOK, BLACK}; board->board[7][7] = (Piece){ROOK, BLACK};
    board->board[7][1] = (Piece){KNIGHT, BLACK}; board->board[7][6] = (Piece){KNIGHT, BLACK};
    board->board[7][2] = (Piece){BISHOP, BLACK}; board->board[7][5] = (Piece){BISHOP, BLACK};
    board->board[7][3] = (Piece){QUEEN, BLACK}; board->board[7][4] = (Piece){KING, BLACK};
}

void print_board(const ChessBoard *board) {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (board->board[i][j].type == EMPTY) {
                printf(". ");
            } else {
                char piece;
                switch (board->board[i][j].type) {
                    case PAWN: piece = 'P'; break;
                    case KNIGHT: piece = 'N'; break;
                    case BISHOP: piece = 'B'; break;
                    case ROOK: piece = 'R'; break;
                    case QUEEN: piece = 'Q'; break;
                    case KING: piece = 'K'; break;
                    default: piece = '?';
                }
                printf("%c%c ", board->board[i][j].color == WHITE ? piece : tolower(piece));
            }
        }
        printf("\n");
    }
    printf("\n");
}

int evaluate_board(const ChessBoard *board) {
    int score = 0;
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            Piece current = board->board[i][j];
            if (current.type != EMPTY) {
                int value = 0;
                switch (current.type) {
                    case PAWN: value = 1; break;
                    case KNIGHT: value = 3; break;
                    case BISHOP: value = 3; break;
                    case ROOK: value = 5; break;
                    case QUEEN: value = 9; break;
                    case KING: value = 100; break;
                }
                score += (current.color == WHITE) ? value : -value;
            }
        }
    }
    return score;
}

bool is_valid_move(ChessBoard *board, int from_row, int from_col, int to_row, int to_col) {
    if (to_row < 0 || to_row >= BOARD_SIZE || to_col < 0 || to_col >= BOARD_SIZE) return false;
    if (board->board[from_row][from_col].type == EMPTY) return false;
    if (board->board[to_row][to_col].type != EMPTY && 
       board->board[to_row][to_col].color == board->board[from_row][from_col].color) return false;
    // This example does not validate specific moves - that's a future enhancement.
    return true;
}

void make_move(ChessBoard *board, int from_row, int from_col, int to_row, int to_col) {
    board->board[to_row][to_col] = board->board[from_row][from_col];
    board->board[from_row][from_col].type = EMPTY;
}

int minimax(ChessBoard *board, int depth, int is_maximizing_player, int alpha, int beta) {
    if (depth == 0) return evaluate_board(board);
    
    if (is_maximizing_player) {
        int max_eval = -INFINITY;
        for (int r = 0; r < BOARD_SIZE; r++) {
            for (int c = 0; c < BOARD_SIZE; c++) {
                for (int rr = 0; rr < BOARD_SIZE; rr++) {
                    for (int cc = 0; cc < BOARD_SIZE; cc++) {
                        if (is_valid_move(board, r, c, rr, cc)) {
                            ChessBoard temp_board = *board;
                            make_move(&temp_board, r, c, rr, cc);
                            int eval = minimax(&temp_board, depth - 1, false, alpha, beta);
                            max_eval = (max_eval > eval) ? max_eval : eval;
                            alpha = (alpha > eval) ? alpha : eval;
                            if (beta <= alpha) break;
                        }
                    }
                }
            }
        }
        return max_eval;
    } else {
        int min_eval = INFINITY;
        for (int r = 0; r < BOARD_SIZE; r++) {
            for (int c = 0; c < BOARD_SIZE; c++) {
                for (int rr = 0; rr < BOARD_SIZE; rr++) {
                    for (int cc = 0; cc < BOARD_SIZE; cc++) {
                        if (is_valid_move(board, r, c, rr, cc)) {
                            ChessBoard temp_board = *board;
                            make_move(&temp_board, r, c, rr, cc);
                            int eval = minimax(&temp_board, depth - 1, true, alpha, beta);
                            min_eval = (min_eval < eval) ? min_eval : eval;
                            beta = (beta < eval) ? beta : eval;
                            if (beta <= alpha) break;
                        }
                    }
                }
            }
        }
        return min_eval;
    }
}

void ai_move(ChessBoard *board) {
    int best_value = -INFINITY;
    int best_move_from_row = 0, best_move_from_col = 0;
    int best_move_to_row = 0, best_move_to_col = 0;

    for (int r = 0; r < BOARD_SIZE; r++) {
        for (int c = 0; c < BOARD_SIZE; c++) {
            for (int rr = 0; rr < BOARD_SIZE; rr++) {
                for (int cc = 0; cc < BOARD_SIZE; cc++) {
                    if (is_valid_move(board, r, c, rr, cc)) {
                        ChessBoard temp_board = *board;
                        make_move(&temp_board, r, c, rr, cc);
                        int move_value = minimax(&temp_board, 3, false, -INFINITY, INFINITY);
                        if (move_value > best_value) {
                            best_value = move_value;
                            best_move_from_row = r;
                            best_move_from_col = c;
                            best_move_to_row = rr;
                            best_move_to_col = cc;
                        }
                    }
                }
            }
        }
    }

    make_move(board, best_move_from_row, best_move_from_col, best_move_to_row, best_move_to_col);
}

int main() {
    ChessBoard board;
    initialize_board(&board);
    while (true) {
        print_board(&board);
        ai_move(&board);
        print_board(&board);
    }
    return 0;
}