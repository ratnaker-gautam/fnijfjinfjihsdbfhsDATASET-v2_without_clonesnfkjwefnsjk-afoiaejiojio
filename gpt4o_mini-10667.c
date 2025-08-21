//GPT-4o-mini DATASET v1.0 Category: Chess AI ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BOARD_SIZE 8

typedef struct {
    char board[BOARD_SIZE][BOARD_SIZE];
} ChessBoard;

void initializeBoard(ChessBoard *chessBoard) {
    const char *initialSetup[BOARD_SIZE] = {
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
        strcpy(chessBoard->board[i], initialSetup[i]);
    }
}

void printBoard(const ChessBoard *chessBoard) {
    printf("  a b c d e f g h\n");
    for (int i = 0; i < BOARD_SIZE; i++) {
        printf("%d ", 8 - i);
        for (int j = 0; j < BOARD_SIZE; j++) {
            printf("%c ", chessBoard->board[i][j]);
        }
        printf("\n");
    }
}

int isMoveValid(ChessBoard *chessBoard, int start_x, int start_y, int end_x, int end_y) {
    // Simple move validation: within bounds and destination is not occupied by the same color piece (not complete)
    if (end_x < 0 || end_x >= BOARD_SIZE || end_y < 0 || end_y >= BOARD_SIZE) {
        return 0;
    }
    
    char piece = chessBoard->board[start_x][start_y];
    char destination = chessBoard->board[end_x][end_y];

    if ((piece >= 'A' && piece <= 'Z' && destination >= 'A' && destination <= 'Z') || 
        (piece >= 'a' && piece <= 'z' && destination >= 'a' && destination <= 'z')) {
        return 0; // Cannot capture own piece
    }

    return 1; // The move is valid for now
}

void makeMove(ChessBoard *chessBoard, int start_x, int start_y, int end_x, int end_y) {
    chessBoard->board[end_x][end_y] = chessBoard->board[start_x][start_y];
    chessBoard->board[start_x][start_y] = '.';
}

void getUserMove(int *start_x, int *start_y, int *end_x, int *end_y) {
    char start[3], end[3];
    printf("Enter your move (e.g., e2 e4): ");
    scanf("%s %s", start, end);

    *start_x = 8 - (start[1] - '0');
    *start_y = start[0] - 'a';
    *end_x = 8 - (end[1] - '0');
    *end_y = end[0] - 'a';
}

void simpleAI(ChessBoard *chessBoard, int *ai_start_x, int *ai_start_y, int *ai_end_x, int *ai_end_y) {
    // Find the first valid move for AI (very basic implementation)
    for (int x = 0; x < BOARD_SIZE; x++) {
        for (int y = 0; y < BOARD_SIZE; y++) {
            if (chessBoard->board[x][y] >= 'A' && chessBoard->board[x][y] <= 'Z') {
                for (int dx = -1; dx <= 1; dx++) {
                    for (int dy = -1; dy <= 1; dy++) {
                        if (dx == 0 && dy == 0) continue; // skip same position
                        int new_x = x + dx;
                        int new_y = y + dy;
                        if (isMoveValid(chessBoard, x, y, new_x, new_y)) {
                            *ai_start_x = x;
                            *ai_start_y = y;
                            *ai_end_x = new_x;
                            *ai_end_y = new_y;
                            return;
                        }
                    }
                }
            }
        }
    }
}

int main() {
    ChessBoard chessBoard;
    initializeBoard(&chessBoard);
    
    while (1) {
        printBoard(&chessBoard);

        int start_x, start_y, end_x, end_y;
        getUserMove(&start_x, &start_y, &end_x, &end_y);

        if (isMoveValid(&chessBoard, start_x, start_y, end_x, end_y)) {
            makeMove(&chessBoard, start_x, start_y, end_x, end_y);
        } else {
            printf("Invalid move! Try again.\n");
            continue;
        }

        // AI Move
        int ai_start_x, ai_start_y, ai_end_x, ai_end_y;
        simpleAI(&chessBoard, &ai_start_x, &ai_start_y, &ai_end_x, &ai_end_y);
        makeMove(&chessBoard, ai_start_x, ai_start_y, ai_end_x, ai_end_y);
    }

    return 0;
}