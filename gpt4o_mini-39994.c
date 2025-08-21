//GPT-4o-mini DATASET v1.0 Category: Chess AI ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

#define BOARD_SIZE 8

typedef struct {
    char board[BOARD_SIZE][BOARD_SIZE];
} ChessBoard;

void initializeBoard(ChessBoard *board) {
    const char *initialSetup[BOARD_SIZE] = {
        "rnbqkbnr",
        "pppppppp",
        "--------",
        "--------",
        "--------",
        "--------",
        "PPPPPPPP",
        "RNBQKBNR"
    };
    
    for (int i = 0; i < BOARD_SIZE; i++) {
        strcpy(board->board[i], initialSetup[i]);
    }
}

void printBoard(const ChessBoard *board) {
    printf("\n  a b c d e f g h\n");
    for (int i = 0; i < BOARD_SIZE; i++) {
        printf("%d ", BOARD_SIZE - i);
        for (int j = 0; j < BOARD_SIZE; j++) {
            printf("%c ", board->board[i][j]);
        }
        printf("\n");
    }
    printf("\n");
}

bool isMoveValid(const ChessBoard *board, int startX, int startY, int endX, int endY) {
    char piece = board->board[startX][startY];

    // Validate move (basic logic for demonstration)
    if (piece == '-') return false; // Empty square
    if (endX < 0 || endX >= BOARD_SIZE || endY < 0 || endY >= BOARD_SIZE) return false; // Out of bounds
    if (piece >= 'A' && board->board[endX][endY] >= 'A') return false; // Can't capture own piece

    return true; // Placeholder only; actual move validation should be implemented
}

void makeMove(ChessBoard *board, int startX, int startY, int endX, int endY) {
    board->board[endX][endY] = board->board[startX][startY];
    board->board[startX][startY] = '-';
}

int evaluateBoard(const ChessBoard *board) {
    int materialValue = 0;
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            char piece = board->board[i][j];
            switch (piece) {
                case 'P': materialValue += 1; break;
                case 'N': materialValue += 3; break;
                case 'B': materialValue += 3; break;
                case 'R': materialValue += 5; break;
                case 'Q': materialValue += 9; break;
                case 'K': materialValue += 0; break; // Kings are not evaluated
                case 'p': materialValue -= 1; break;
                case 'n': materialValue -= 3; break;
                case 'b': materialValue -= 3; break;
                case 'r': materialValue -= 5; break;
                case 'q': materialValue -= 9; break;
                case 'k': materialValue -= 0; break; // Kings are not evaluated
                default: break;
            }
        }
    }
    return materialValue;
}

void playAI(ChessBoard *board) {
    int bestValue = -1000;
    int bestX = -1, bestY = -1, moveToX = -1, moveToY = -1;

    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (board->board[i][j] >= 'A') { // AI plays white
                for (int x = 0; x < BOARD_SIZE; x++) {
                    for (int y = 0; y < BOARD_SIZE; y++) {
                        if (isMoveValid(board, i, j, x, y)) {
                            ChessBoard tempBoard = *board;
                            makeMove(&tempBoard, i, j, x, y);
                            int boardValue = evaluateBoard(&tempBoard);
                            if (boardValue > bestValue) {
                                bestValue = boardValue;
                                bestX = i;
                                bestY = j;
                                moveToX = x;
                                moveToY = y;
                            }
                        }
                    }
                }
            }
        }
    }

    if (bestX != -1) {
        makeMove(board, bestX, bestY, moveToX, moveToY);
        printf("AI plays: %c%d to %c%d\n", 'a' + bestY, BOARD_SIZE - bestX, 'a' + moveToY, BOARD_SIZE - moveToX);
    } else {
        printf("No valid moves available for AI.\n");
    }
}

int main() {
    ChessBoard board;
    initializeBoard(&board);
    char input[100];
    
    while (true) {
        printBoard(&board);
        printf("Enter your move (e.g., e2 e4) or 'exit' to quit: ");
        fgets(input, sizeof(input), stdin);

        if (strcmp(input, "exit\n") == 0) break;

        int startX, startY, endX, endY;
        sscanf(input, "%c%d %c%d", &input[0], &startY, &input[2], &endY);
        startX = BOARD_SIZE - startY;
        endX = BOARD_SIZE - endY;
        startY -= 'a';
        endY -= 'a';
        
        if (isMoveValid(&board, startX, startY, endX, endY)) {
            makeMove(&board, startX, startY, endX, endY);
            playAI(&board);
        } else {
            printf("Invalid move, try again.\n");
        }
    }

    return 0;
}