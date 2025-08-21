//GPT-4o-mini DATASET v1.0 Category: Chess engine ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define SIZE 8

char board[SIZE][SIZE];

void initializeBoard() {
    const char* pieces[2][8] = {
        {" r ", " n ", " b ", " q ", " k ", " b ", " n ", " r "},
        {" R ", " N ", " B ", " Q ", " K ", " B ", " N ", " R "}
    };

    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (i == 1) {
                board[i][j] = pieces[0][j][1];  // Black pawns
            } else if (i == 0) {
                board[i][j] = pieces[0][j][0];  // Black major pieces
            } else if (i == 6) {
                board[i][j] = pieces[1][j][1];  // White pawns
            } else if (i == 7) {
                board[i][j] = pieces[1][j][0];  // White major pieces
            } else {
                board[i][j] = " . ";  // Empty squares
            }
        }
    }
}

void printBoard() {
    printf("\n");
    for (int i = SIZE - 1; i >= 0; i--) {
        printf("%d ", i + 1);
        for (int j = 0; j < SIZE; j++) {
            printf("%s", board[i][j]);
        }
        printf("\n");
    }
    printf("  a   b   c   d   e   f   g   h\n");
    printf("\n");
}

int isMoveValid(int startX, int startY, int endX, int endY) {
    // Basic check, should be more meat!
    if (startX < 0 || startX >= SIZE || startY < 0 || startY >= SIZE ||
        endX < 0 || endX >= SIZE || endY < 0 || endY >= SIZE ||
        (startX == endX && startY == endY)) {
        return 0;
    }
    return 1;
}

void makeMove(int startX, int startY, int endX, int endY) {
    board[endX][endY] = board[startX][startY];
    board[startX][startY] = " . ";  // Leave the start position empty
}

void processMove(char *move) {
    int startX = move[1] - '1';
    int startY = move[0] - 'a';
    int endX = move[4] - '1';
    int endY = move[3] - 'a';
    
    if (isMoveValid(startX, startY, endX, endY)) {
        makeMove(startX, startY, endX, endY);
        printf("Move made! %s\n", move);
    } else {
        printf("Oops! Invalid move. Try again!\n");
    }
}

int main() {
    char move[6];
    initializeBoard();
    
    printf("Welcome to the Cheerful Chess Game! 😊\n");
    while (1) {
        printBoard();
        printf("Enter your move (e.g., e2 e4 or 'exit' to quit): ");
        fgets(move, 6, stdin);
        
        if (strncmp(move, "exit", 4) == 0) {
            printf("Thanks for playing! Bye! 👋\n");
            break;
        }
        
        if (strlen(move) < 5) {
            printf("Invalid format! Please use 'e2 e4' style.\n");
            continue;
        }
        
        // Replace space with a null terminator for convenience
        move[2] = ' ';
        processMove(move);
    }

    return 0;
}