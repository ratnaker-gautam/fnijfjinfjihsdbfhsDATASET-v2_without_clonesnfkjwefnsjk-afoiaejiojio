//GPT-4o-mini DATASET v1.0 Category: Chess AI ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

#define BOARD_SIZE 8

typedef struct {
    char board[BOARD_SIZE][BOARD_SIZE];
} ChessBoard;

void initialize_board(ChessBoard *chessBoard) {
    const char *initial_setup[BOARD_SIZE] = {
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
        strcpy(chessBoard->board[i], initial_setup[i]);
    }
}

void print_board(const ChessBoard *chessBoard) {
    printf("\n");
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            printf("%c ", chessBoard->board[i][j]);
        }
        printf("\n");
    }
    printf("\n");
}

bool is_valid_move(const ChessBoard *chessBoard, int startX, int startY, int endX, int endY) {
    char piece = chessBoard->board[startX][startY];

    if (piece == '.') return false; // No piece to move
    if (endX < 0 || endX >= BOARD_SIZE || endY < 0 || endY >= BOARD_SIZE) return false; // Move out of bounds

    // Implement simple moving rules (only for demonstration, not complete rules)
    if (piece == 'P' && endX == startX - 1 && endY == startY) return true; // Pawn move
    if (piece == 'p' && endX == startX + 1 && endY == startY) return true; // Pawn move

    return false; // Other moves are not valid for this simple example
}

void make_move(ChessBoard *chessBoard, int startX, int startY, int endX, int endY) {
    chessBoard->board[endX][endY] = chessBoard->board[startX][startY];
    chessBoard->board[startX][startY] = '.';
}

void ai_move(ChessBoard *chessBoard) {
    // Simple AI: Move the first valid pawn it finds
    for (int i = BOARD_SIZE - 1; i >= 0; i--) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (chessBoard->board[i][j] == 'P' && is_valid_move(chessBoard, i, j, i - 1, j)) {
                make_move(chessBoard, i, j, i - 1, j);
                printf("AI moved P from (%d, %d) to (%d, %d)\n", i, j, i - 1, j);
                return;
            }
        }
    }
}

int main() {
    ChessBoard chessBoard;
    initialize_board(&chessBoard);
    print_board(&chessBoard);

    int startX, startY, endX, endY;
    while (true) {
        printf("Enter your move (startX startY endX endY) or -1 -1 to exit: ");
        scanf("%d %d %d %d", &startX, &startY, &endX, &endY);
        
        if (startX == -1 && startY == -1) break; // Exit on -1 -1

        if (is_valid_move(&chessBoard, startX, startY, endX, endY)) {
            make_move(&chessBoard, startX, startY, endX, endY);
            print_board(&chessBoard);
            ai_move(&chessBoard);
            print_board(&chessBoard);
        } else {
            printf("Invalid move. Try again.\n");
        }
    }

    return 0;
}