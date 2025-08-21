//GPT-4o-mini DATASET v1.0 Category: Chess engine ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>

#define SIZE 8
#define EMPTY ' '
#define WHITE_KING 'K'
#define BLACK_KING 'k'

typedef struct {
    char board[SIZE][SIZE];
} ChessBoard;

void initializeBoard(ChessBoard *board) {
    // Initializing the board with empty spaces
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            board->board[i][j] = EMPTY;
        }
    }
    // Placing Kings like star-crossed lovers
    board->board[0][4] = WHITE_KING; // Romeo
    board->board[7][4] = BLACK_KING; // Juliet
}

void displayBoard(ChessBoard *board) {
    printf("   a b c d e f g h\n");
    printf("  -----------------\n");
    for (int i = 0; i < SIZE; i++) {
        printf("%d| ", 8 - i);
        for (int j = 0; j < SIZE; j++) {
            printf("%c ", board->board[i][j]);
        }
        printf("|\n");
    }
    printf("  -----------------\n");
}

int isValidMove(int startX, int startY, int endX, int endY, ChessBoard *board) {
    // It’s a simple rule: move to an empty space!
    if (board->board[endX][endY] == EMPTY) {
        return 1; // Move is valid
    }
    return 0; // Move is invalid
}

void makeMove(int startX, int startY, int endX, int endY, ChessBoard *board) {
    // Move the King (Romeo or Juliet) with a lover's grace
    if (isValidMove(startX, startY, endX, endY, board)) {
        board->board[endX][endY] = board->board[startX][startY];
        board->board[startX][startY] = EMPTY;
        printf("Move made: %c moves from (%d, %d) to (%d, %d)\n", 
               board->board[endX][endY], 8 - startX, startY + 1, 8 - endX, endY + 1);
    } else {
        printf("Oh woe! That move cannot be made.\n");
    }
}

int main() {
    ChessBoard board;
    initializeBoard(&board);
    displayBoard(&board);
    
    // A tale of moves, like the fates of two lovers
    char command[10];
    while (1) {
        printf("Enter your move (e.g., e2 e4) or 'exit' to end: ");
        fgets(command, sizeof(command), stdin);
        if (strcmp(command, "exit\n") == 0) break;

        int startX, startY, endX, endY;
        char startCol, endCol;

        // Parse the input
        if (sscanf(command, "%c%d %c%d", &startCol, &startX, &endCol, &endX) == 4) {
            startY = startCol - 'a';
            endY = endCol - 'a';
            startX = SIZE - startX; // Invert for array index
            endX = SIZE - endX;     // Invert for array index

            makeMove(startX, startY, endX, endY, &board);
        } else {
            printf("Alas! The command is illegible, try again.\n");
        }

        displayBoard(&board);
    }

    printf("Farewell, dear friend. The chess board lies still now.\n");
    return 0;
}