//GPT-4o-mini DATASET v1.0 Category: Chess AI ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define SIZE 8

char board[SIZE][SIZE];

void initializeBoard() {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (i == 1) board[i][j] = 'P'; // White pawns
            else if (i == 6) board[i][j] = 'p'; // Black pawns
            else board[i][j] = ' ';
        }
    }
    board[0][0] = 'R'; board[0][1] = 'N'; board[0][2] = 'B'; board[0][3] = 'Q'; board[0][4] = 'K'; board[0][5] = 'B'; board[0][6] = 'N'; board[0][7] = 'R'; // White pieces
    board[7][0] = 'r'; board[7][1] = 'n'; board[7][2] = 'b'; board[7][3] = 'q'; board[7][4] = 'k'; board[7][5] = 'b'; board[7][6] = 'n'; board[7][7] = 'r'; // Black pieces
}

void printBoard() {
    printf("\n  a b c d e f g h\n");
    for (int i = 0; i < SIZE; i++) {
        printf("%d ", SIZE - i);
        for (int j = 0; j < SIZE; j++) {
            printf("%c ", board[i][j]);
        }
        printf("\n");
    }
}

bool isValidMove(int startX, int startY, int endX, int endY) {
    // Basic validation rule: move must stay on the board and not capture own piece.
    if (endX < 0 || endY < 0 || endX >= SIZE || endY >= SIZE) return false;
    if (board[startX][startY] == ' ' || (board[endX][endY] != ' ' && (board[startX][startY] >= 'A' && board[endX][endY] >= 'A'))) return false;
    return true;
}

void makeMove(int startX, int startY, int endX, int endY) {
    board[endX][endY] = board[startX][startY];
    board[startX][startY] = ' ';
}

// A very crude AI that makes random valid moves
void aiMakeMove() {
    int startX, startY, endX, endY;
    while (true) {
        startX = rand() % 8;
        startY = rand() % 8;
        endX = startX + (rand() % 3 - 1); // Move in one of the three directions
        endY = startY + (rand() % 3 - 1);

        if (isValidMove(startX, startY, endX, endY)) {
            makeMove(startX, startY, endX, endY);
            break;
        }
    }
}

int main() {
    srand(time(NULL));
    initializeBoard();
    char input[5];
    int startX, startY, endX, endY;

    while (true) {
        printBoard();
        printf("Enter your move (e.g., e2 e4): ");
        fgets(input, sizeof(input), stdin);

        startX = SIZE - (input[1] - '0');
        startY = input[0] - 'a';
        endX = SIZE - (input[4] - '0');
        endY = input[3] - 'a';

        if (isValidMove(startX, startY, endX, endY)) {
            makeMove(startX, startY, endX, endY);
            aiMakeMove();
        } else {
            printf("Invalid move, try again.\n");
        }

        // Here you could add conditions to check for checkmate or stalemate.
    }

    return 0;
}