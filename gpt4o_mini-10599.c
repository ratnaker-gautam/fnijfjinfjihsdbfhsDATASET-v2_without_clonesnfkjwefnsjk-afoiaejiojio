//GPT-4o-mini DATASET v1.0 Category: Chess AI ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BOARD_SIZE 8
#define MAX_MOVES 50

typedef enum { EMPTY, WHITE, BLACK } Piece;
typedef struct {
    Piece squares[BOARD_SIZE][BOARD_SIZE];
} Board;

typedef struct {
    int x, y;
} Move;

typedef struct {
    Move moves[MAX_MOVES];
    int count;
} MoveList;

// Function prototypes
void initializeBoard(Board *board);
void printBoard(const Board *board);
int isMoveValid(const Board *board, Move move, Piece player);
MoveList getValidMoves(const Board *board, Piece player);
Piece checkWinner(const Board *board);
void makeMove(Board *board, Move move, Piece player);
int minimax(Board board, int depth, int alpha, int beta, int maximizingPlayer);

int main() {
    Board board;
    initializeBoard(&board);
    Piece currentPlayer = WHITE;
    Move move;
    int depth;

    while (1) {
        printBoard(&board);
        Piece winner = checkWinner(&board);
        if (winner != EMPTY) {
            printf("Player %s wins!\n", winner == WHITE ? "White" : "Black");
            break;
        }

        if (currentPlayer == WHITE) {
            printf("White's Turn: Enter move (e.g. 0 1 for row 0, col 1): ");
            scanf("%d %d", &move.x, &move.y);
        } else {
            depth = 3; // Set depth for AI decision
            move = getValidMoves(&board, BLACK).moves[minimax(board, depth, -1000, 1000, 0)];
            printf("Black's Move: %d %d\n", move.x, move.y);
        }

        if (isMoveValid(&board, move, currentPlayer)) {
            makeMove(&board, move, currentPlayer);
            currentPlayer = (currentPlayer == WHITE) ? BLACK : WHITE;
        } else {
            printf("Invalid Move! Try again.\n");
        }
    }
    return 0;
}

void initializeBoard(Board *board) {
    memset(board->squares, EMPTY, sizeof(board->squares));
    // Initial placement of pieces (for simplicity, only pawns shown)
    for (int i = 0; i < BOARD_SIZE; i++) {
        board->squares[1][i] = WHITE; // White pawns
        board->squares[6][i] = BLACK; // Black pawns
    }
}

void printBoard(const Board *board) {
    printf("\n  0 1 2 3 4 5 6 7\n");
    for (int row = 0; row < BOARD_SIZE; row++) {
        printf("%d ", row);
        for (int col = 0; col < BOARD_SIZE; col++) {
            switch (board->squares[row][col]) {
                case WHITE: printf("W "); break;
                case BLACK: printf("B "); break;
                default: printf(". "); break;
            }
        }
        printf("\n");
    }
}

int isMoveValid(const Board *board, Move move, Piece player) {
    if (move.x < 0 || move.x >= BOARD_SIZE || move.y < 0 || move.y >= BOARD_SIZE)
        return 0; // Out of bounds
    if (board->squares[move.x][move.y] != EMPTY)
        return 0; // Not an empty square

    return 1; // Valid move
}

MoveList getValidMoves(const Board *board, Piece player) {
    MoveList list = { .count = 0 };
    for (int row = 0; row < BOARD_SIZE; row++) {
        for (int col = 0; col < BOARD_SIZE; col++) {
            Move move = { row, col };
            if (isMoveValid(board, move, player)) {
                list.moves[list.count++] = move;
            }
        }
    }
    return list;
}

Piece checkWinner(const Board *board) {
    int whiteCount = 0, blackCount = 0;
    for (int row = 0; row < BOARD_SIZE; row++) {
        for (int col = 0; col < BOARD_SIZE; col++) {
            if (board->squares[row][col] == WHITE) whiteCount++;
            if (board->squares[row][col] == BLACK) blackCount++;
        }
    }
    if (whiteCount == 0) return BLACK;
    if (blackCount == 0) return WHITE;
    return EMPTY;
}

void makeMove(Board *board, Move move, Piece player) {
    board->squares[move.x][move.y] = player;
}

int minimax(Board board, int depth, int alpha, int beta, int maximizingPlayer) {
    Piece winner = checkWinner(&board);
    if (depth == 0 || winner != EMPTY) {
        return (winner == WHITE) ? 10 - depth : (winner == BLACK) ? depth - 10 : 0;
    }

    MoveList moves = getValidMoves(&board, maximizingPlayer == 1 ? WHITE : BLACK);
    if (maximizingPlayer) {
        int maxEval = -1000;
        for (int i = 0; i < moves.count; i++) {
            Board newBoard = board;
            makeMove(&newBoard, moves.moves[i], WHITE);
            int eval = minimax(newBoard, depth - 1, alpha, beta, 0);
            maxEval = (eval > maxEval) ? eval : maxEval;
            alpha = (eval > alpha) ? eval : alpha;
            if (beta <= alpha) break;
        }
        return maxEval;
    } else {
        int minEval = 1000;
        for (int i = 0; i < moves.count; i++) {
            Board newBoard = board;
            makeMove(&newBoard, moves.moves[i], BLACK);
            int eval = minimax(newBoard, depth - 1, alpha, beta, 1);
            minEval = (eval < minEval) ? eval : minEval;
            beta = (eval < beta) ? eval : beta;
            if (beta <= alpha) break;
        }
        return minEval;
    }
}