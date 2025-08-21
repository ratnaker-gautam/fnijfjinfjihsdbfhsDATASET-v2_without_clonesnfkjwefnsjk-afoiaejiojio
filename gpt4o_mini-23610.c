//GPT-4o-mini DATASET v1.0 Category: Chess AI ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BOARD_SIZE 8

typedef enum { EMPTY, WHITE, BLACK } Piece;
typedef struct {
    Piece board[BOARD_SIZE][BOARD_SIZE];
} ChessBoard;

void initialize_board(ChessBoard *cb) {
    memset(cb->board, EMPTY, sizeof(cb->board));
    cb->board[0][0] = cb->board[0][7] = WHITE;
    cb->board[0][1] = cb->board[0][6] = WHITE;
    cb->board[0][2] = cb->board[0][5] = WHITE;
    cb->board[0][3] = WHITE; // Queen
    cb->board[0][4] = WHITE; // King

    for (int i = 0; i < BOARD_SIZE; i++) {
        cb->board[1][i] = WHITE; // Pawns
        cb->board[6][i] = BLACK; // Pawns
    }

    cb->board[7][0] = cb->board[7][7] = BLACK;
    cb->board[7][1] = cb->board[7][6] = BLACK;
    cb->board[7][2] = cb->board[7][5] = BLACK;
    cb->board[7][3] = BLACK; // Queen
    cb->board[7][4] = BLACK; // King
}

void print_board(const ChessBoard *cb) {
    for (int i = BOARD_SIZE - 1; i >= 0; i--) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            switch (cb->board[i][j]) {
                case WHITE: printf("W "); break;
                case BLACK: printf("B "); break;
                case EMPTY: printf(". "); break;
            }
        }
        printf("\n");
    }
    printf("\n");
}

int evaluate_board(const ChessBoard *cb) {
    int score = 0;
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (cb->board[i][j] == WHITE) score++;
            else if (cb->board[i][j] == BLACK) score--;
        }
    }
    return score;
}

int minimax(ChessBoard *cb, int depth, int isMaximizing) {
    int score = evaluate_board(cb);
    if (depth == 0 || score == 8 || score == -8) {
        return score;
    }

    if (isMaximizing) {
        int bestScore = -1000;
        for (int i = 0; i < BOARD_SIZE; i++) {
            for (int j = 0; j < BOARD_SIZE; j++) {
                if (cb->board[i][j] == WHITE) {
                    // Generate potential moves (placeholder)
                    for (int x = 0; x < BOARD_SIZE; x++) {
                        for (int y = 0; y < BOARD_SIZE; y++) {
                            if (cb->board[x][y] == EMPTY) {
                                ChessBoard newBoard = *cb;
                                newBoard.board[x][y] = WHITE;
                                newBoard.board[i][j] = EMPTY;
                                int moveScore = minimax(&newBoard, depth - 1, 0);
                                bestScore = (moveScore > bestScore) ? moveScore : bestScore;
                            }
                        }
                    }
                }
            }
        }
        return bestScore;
    } else {
        int bestScore = 1000;
        for (int i = 0; i < BOARD_SIZE; i++) {
            for (int j = 0; j < BOARD_SIZE; j++) {
                if (cb->board[i][j] == BLACK) {
                    // Generate potential moves (placeholder)
                    for (int x = 0; x < BOARD_SIZE; x++) {
                        for (int y = 0; y < BOARD_SIZE; y++) {
                            if (cb->board[x][y] == EMPTY) {
                                ChessBoard newBoard = *cb;
                                newBoard.board[x][y] = BLACK;
                                newBoard.board[i][j] = EMPTY;
                                int moveScore = minimax(&newBoard, depth - 1, 1);
                                bestScore = (moveScore < bestScore) ? moveScore : bestScore;
                            }
                        }
                    }
                }
            }
        }
        return bestScore;
    }
}

void ai_move(ChessBoard *cb) {
    int bestScore = -1000;
    ChessBoard bestMove;
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (cb->board[i][j] == WHITE) {
                for (int x = 0; x < BOARD_SIZE; x++) {
                    for (int y = 0; y < BOARD_SIZE; y++) {
                        if (cb->board[x][y] == EMPTY) {
                            ChessBoard newBoard = *cb;
                            newBoard.board[x][y] = WHITE;
                            newBoard.board[i][j] = EMPTY;
                            int moveScore = minimax(&newBoard, 2, 0);
                            if (moveScore > bestScore) {
                                bestScore = moveScore;
                                bestMove = newBoard;
                            }
                        }
                    }
                }
            }
        }
    }
    *cb = bestMove;
}

int main() {
    ChessBoard cb;
    initialize_board(&cb);
    print_board(&cb);
  
    while (1) {
        ai_move(&cb);
        print_board(&cb);
        // Add user input for manual play if desired
    }

    return 0;
}