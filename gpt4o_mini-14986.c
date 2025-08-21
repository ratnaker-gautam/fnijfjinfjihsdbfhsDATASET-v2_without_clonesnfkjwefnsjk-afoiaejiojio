//GPT-4o-mini DATASET v1.0 Category: Chess AI ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define SIZE 8

// Chess piece representation
typedef enum { EMPTY, PAWN, KNIGHT, BISHOP, ROOK, QUEEN, KING } Piece;
typedef enum { WHITE, BLACK } Color;

typedef struct {
    Piece piece;
    Color color;
} Square;

typedef struct {
    Square board[SIZE][SIZE];
} ChessBoard;

void initializeBoard(ChessBoard *chessBoard) {
    // Initialize empty squares
    for (int i = 0; i < SIZE; i++)
        for (int j = 0; j < SIZE; j++)
            chessBoard->board[i][j].piece = EMPTY;

    // Set up pieces for the two players
    for (int i = 0; i < SIZE; i++) {
        chessBoard->board[1][i] = (Square){ PAWN, WHITE };
        chessBoard->board[6][i] = (Square){ PAWN, BLACK };
    }

    // Rooks
    chessBoard->board[0][0] = chessBoard->board[0][7] = (Square){ ROOK, WHITE };
    chessBoard->board[7][0] = chessBoard->board[7][7] = (Square){ ROOK, BLACK };

    // Knights
    chessBoard->board[0][1] = chessBoard->board[0][6] = (Square){ KNIGHT, WHITE };
    chessBoard->board[7][1] = chessBoard->board[7][6] = (Square){ KNIGHT, BLACK };

    // Bishops
    chessBoard->board[0][2] = chessBoard->board[0][5] = (Square){ BISHOP, WHITE };
    chessBoard->board[7][2] = chessBoard->board[7][5] = (Square){ BISHOP, BLACK };

    // Queens
    chessBoard->board[0][3] = (Square){ QUEEN, WHITE };
    chessBoard->board[7][3] = (Square){ QUEEN, BLACK };

    // Kings
    chessBoard->board[0][4] = (Square){ KING, WHITE };
    chessBoard->board[7][4] = (Square){ KING, BLACK };
}

void printBoard(ChessBoard *chessBoard) {
    char *pieces[] = { ".", "P", "N", "B", "R", "Q", "K" };
    for (int i = SIZE - 1; i >= 0; i--) {
        printf("%d ", i + 1);
        for (int j = 0; j < SIZE; j++) {
            if (chessBoard->board[i][j].piece == EMPTY)
                printf(". ");
            else if (chessBoard->board[i][j].color == WHITE)
                printf("%s ", pieces[chessBoard->board[i][j].piece]);
            else
                printf("%s ", pieces[chessBoard->board[i][j].piece]);
        }
        printf("\n");
    }
    printf("  a b c d e f g h\n");
}

int isValidMove(ChessBoard *chessBoard, int start_x, int start_y, int end_x, int end_y) {
    if (end_x < 0 || end_x >= SIZE || end_y < 0 || end_y >= SIZE) return 0; // Out of bounds
    if (chessBoard->board[start_x][start_y].piece == EMPTY) return 0; // No piece
    if (chessBoard->board[end_x][end_y].color == chessBoard->board[start_x][start_y].color) return 0; // Cannot move to own square
    return 1; // Move is valid if it reaches here
}

void makeRandomMove(ChessBoard *chessBoard, Color color) {
    int start_x, start_y, end_x, end_y;
    do {
        start_x = rand() % SIZE;
        start_y = rand() % SIZE;
        end_x = rand() % SIZE;
        end_y = rand() % SIZE;
    } while (!isValidMove(chessBoard, start_x, start_y, end_x, end_y));

    // Move the piece
    chessBoard->board[end_x][end_y] = chessBoard->board[start_x][start_y];
    chessBoard->board[start_x][start_y] = (Square){ EMPTY, WHITE };
}

int main() {
    srand(time(NULL));
    ChessBoard chessBoard;
    initializeBoard(&chessBoard);
    Color currentPlayer = WHITE;

    while (1) {
        printBoard(&chessBoard);
        if (currentPlayer == WHITE) {
            int start_x, start_y, end_x, end_y;
            printf("White's turn (enter move in format 'e2 e4'): ");
            char move[10];
            scanf("%s", move);
            start_x = move[1] - '1';
            start_y = move[0] - 'a';
            end_x = move[4] - '1';
            end_y = move[3] - 'a';

            if (isValidMove(&chessBoard, start_x, start_y, end_x, end_y)) {
                chessBoard.board[end_x][end_y] = chessBoard.board[start_x][start_y];
                chessBoard.board[start_x][start_y] = (Square){ EMPTY, WHITE };
                currentPlayer = BLACK; // Change turn
            } else {
                printf("Invalid Move! Try again.\n");
            }
        } else {
            printf("Black's turn (AI is making a move...)\n");
            makeRandomMove(&chessBoard, BLACK);
            currentPlayer = WHITE; // Change turn
        }
    }

    return 0;
}