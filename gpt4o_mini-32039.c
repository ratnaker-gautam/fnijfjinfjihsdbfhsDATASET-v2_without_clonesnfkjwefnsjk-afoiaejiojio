//GPT-4o-mini DATASET v1.0 Category: Chess AI ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BOARD_SIZE 8
#define WHITE 'W'
#define BLACK 'B'

char board[BOARD_SIZE][BOARD_SIZE];

void initializeBoard() {
    memset(board, ' ', sizeof(board));
    // Place pieces for white
    board[0][0] = board[0][7] = 'R';
    board[0][1] = board[0][6] = 'N';
    board[0][2] = board[0][5] = 'B';
    board[0][3] = 'Q';
    board[0][4] = 'K';
    for (int i = 0; i < BOARD_SIZE; i++) {
        board[1][i] = 'P';
    }
    
    // Place pieces for black
    board[7][0] = board[7][7] = 'r';
    board[7][1] = board[7][6] = 'n';
    board[7][2] = board[7][5] = 'b';
    board[7][3] = 'q';
    board[7][4] = 'k';
    for (int i = 0; i < BOARD_SIZE; i++) {
        board[6][i] = 'p';
    }
}

void printBoard() {
    printf("\n  a b c d e f g h\n");
    for (int i = 0; i < BOARD_SIZE; i++) {
        printf("%d ", BOARD_SIZE - i);
        for (int j = 0; j < BOARD_SIZE; j++) {
            printf("%c ", board[i][j]);
        }
        printf("\n");
    }
}

int evaluateBoard() {
    // Basic evaluation: pieces count
    int score = 0;
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            char piece = board[i][j];
            if (piece == 'P') score += 1;
            else if (piece == 'p') score -= 1;
            if (piece == 'N' || piece == 'n') score += 3;
            else if (piece == 'B' || piece == 'b') score += 3;
            else if (piece == 'R' || piece == 'r') score += 5;
            else if (piece == 'Q' || piece == 'q') score += 9;
            else if (piece == 'K' || piece == 'k') score += 0; // Kings usually not evaluated
        }
    }
    return score;
}

int isValidMove(char piece, int startX, int startY, int endX, int endY) {
    // Basic validation for pawn movement
    if (piece == 'P') {
        return (endX == startX + 1 && startY == endY) || (startX == 1 && endX == 3 && startY == endY);
    } else if (piece == 'p') {
        return (endX == startX - 1 && startY == endY) || (startX == 6 && endX == 4 && startY == endY);
    }
    // Handle other pieces here as well
    return 0;
}

void makeMove(int startX, int startY, int endX, int endY) {
    char piece = board[startX][startY];
    board[endX][endY] = piece;
    board[startX][startY] = ' ';
}

void aiMove() {
    int bestScore = -9999;
    int bestMove[4] = {-1, -1, -1, -1};

    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            char piece = board[i][j];

            if (piece == 'p' || piece == 'P') { // Replace this with actual piece logic
                for (int x = 0; x < BOARD_SIZE; x++) {
                    for (int y = 0; y < BOARD_SIZE; y++) {
                        if (isValidMove(piece, i, j, x, y)) {
                            makeMove(i, j, x, y);
                            int score = evaluateBoard();
                            if (score > bestScore) {
                                bestScore = score;
                                bestMove[0] = i;
                                bestMove[1] = j;
                                bestMove[2] = x;
                                bestMove[3] = y;
                            }
                            makeMove(x, y, i, j); // Undo move
                        }
                    }
                }
            }
        }
    }
    // Execute best move
    if (bestMove[0] != -1) {
        makeMove(bestMove[0], bestMove[1], bestMove[2], bestMove[3]);
    }
}

int main() {
    initializeBoard();
    printBoard();
    while (1) {
        char input[5];
        printf("Enter your move (e.g., e2 e4): ");
        fgets(input, sizeof(input), stdin);
        int startX = BOARD_SIZE - (input[1] - '0');
        int startY = input[0] - 'a';
        int endX = BOARD_SIZE - (input[4] - '0');
        int endY = input[3] - 'a';

        if (isValidMove(board[startX][startY], startX, startY, endX, endY)) {
            makeMove(startX, startY, endX, endY);
            printBoard();
            aiMove();
            printBoard();
        } else {
            printf("Invalid Move!\n");
        }
    }
    return 0;
}