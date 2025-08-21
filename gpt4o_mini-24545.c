//GPT-4o-mini DATASET v1.0 Category: Chess AI ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define SIZE 8

char board[SIZE][SIZE];
const char pieces[] = {'R', 'N', 'B', 'Q', 'K', 'P'};
const char *colors[] = {"White", "Black"};

void initBoard() {
    memset(board, ' ', sizeof(board));
    for (int i = 0; i < SIZE; i++) {
        board[1][i] = 'P';          // White Pawns
        board[6][i] = 'p';          // Black Pawns
    }
    
    board[0][0] = board[0][7] = 'R';  // Rooks
    board[0][1] = board[0][6] = 'N';  // Knights
    board[0][2] = board[0][5] = 'B';  // Bishops
    board[0][3] = 'Q';                 // Queen
    board[0][4] = 'K';                 // King

    board[7][0] = board[7][7] = 'r';  // Rooks
    board[7][1] = board[7][6] = 'n';  // Knights
    board[7][2] = board[7][5] = 'b';  // Bishops
    board[7][3] = 'q';                 // Queen
    board[7][4] = 'k';                 // King
}

void printBoard() {
    printf("  a b c d e f g h\n");
    for (int i = 0; i < SIZE; i++) {
        printf("%d ", 8 - i);
        for (int j = 0; j < SIZE; j++) {
            printf("%c ", board[i][j]);
        }
        printf("\n");
    }
    printf("\n");
}

int isValidMove(int startX, int startY, int endX, int endY) {
    // Basic validation: Move within the same color and not out of bounds
    if (startX < 0 || startX >= SIZE || startY < 0 || startY >= SIZE ||
        endX < 0 || endX >= SIZE || endY < 0 || endY >= SIZE ||
        (board[startX][startY] == ' ')) { // No piece at start location
        return 0;
    }

    if (isupper(board[startX][startY]) && isupper(board[endX][endY])) {
        return 0; // Can't capture own piece
    }
    if (islower(board[startX][startY]) && islower(board[endX][endY])) {
        return 0; // Can't capture own piece
    }

    return 1; // Simplified validation
}

void userMove() {
    char move[5];
    int startX, startY, endX, endY;
    
    printf("Your move (e.g., e2 e4): ");
    fgets(move, sizeof(move), stdin);
    startX = 8 - (move[1] - '0');
    startY = move[0] - 'a';
    endX = 8 - (move[4] - '0');
    endY = move[3] - 'a';

    if (isValidMove(startX, startY, endX, endY)) {
        board[endX][endY] = board[startX][startY];
        board[startX][startY] = ' ';
    } else {
        printf("Invalid move. Try again.\n");
        userMove(); // Retry move
    }
}

void aiMove() {
    srand(time(0));
    int startX, startY, endX, endY;
    
    while (1) {
        startX = rand() % SIZE;
        startY = rand() % SIZE;
        endX = rand() % SIZE;
        endY = rand() % SIZE;

        if (isValidMove(startX, startY, endX, endY)) {
            board[endX][endY] = board[startX][startY];
            board[startX][startY] = ' ';
            break;
        }
    }
    printf("AI moved.\n");
}

int main() {
    initBoard();
    printBoard();

    while (1) {
        userMove();
        printBoard();
        aiMove();
        printBoard();
    }

    return 0;
}