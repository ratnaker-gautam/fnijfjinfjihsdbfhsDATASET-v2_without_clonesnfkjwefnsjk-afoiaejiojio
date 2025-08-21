//GPT-4o-mini DATASET v1.0 Category: Chess engine ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define SIZE 8

char board[SIZE][SIZE];

// Function Declarations
void initializeBoard();
void displayBoard();
int isValidMove(char piece, int startX, int startY, int endX, int endY);
void movePiece(int startX, int startY, int endX, int endY);
int convertPosition(char *pos, int *x, int *y);

int main() {
    char startPos[3], endPos[3];
    int startX, startY, endX, endY;

    printf("Welcome to the Joyful Chess Game! Let's start playing!\n");
    initializeBoard();
    displayBoard();

    while (1) {
        printf("Enter your move (e.g., e2 e4) or 'exit' to quit: ");
        fgets(startPos, sizeof(startPos), stdin);
        
        if (strncmp(startPos, "exit", 4) == 0) {
            printf("Thanks for playing! See you next time!\n");
            break;
        }
        if (convertPosition(startPos, &startX, &startY) == 0) {
            printf("Invalid input! Please try again.\n");
            continue;
        }

        printf("Where do you want to move it? ");
        fgets(endPos, sizeof(endPos), stdin);
        if (convertPosition(endPos, &endX, &endY) == 0) {
            printf("Invalid input! Please try again.\n");
            continue;
        }

        if (isValidMove(board[startX][startY], startX, startY, endX, endY)) {
            movePiece(startX, startY, endX, endY);
            displayBoard();
        } else {
            printf("Oops! That's not a valid move! Try again!\n");
        }
    }
    return 0;
}

void initializeBoard() {
    char initialSetup[SIZE][SIZE] = {
        {'r', 'n', 'b', 'q', 'k', 'b', 'n', 'r'},
        {'p', 'p', 'p', 'p', 'p', 'p', 'p', 'p'},
        {' ', ' ', ' ', ' ', ' ', ' ', ' ', ' '},
        {' ', ' ', ' ', ' ', ' ', ' ', ' ', ' '},
        {' ', ' ', ' ', ' ', ' ', ' ', ' ', ' '},
        {' ', ' ', ' ', ' ', ' ', ' ', ' ', ' '},
        {'P', 'P', 'P', 'P', 'P', 'P', 'P', 'P'},
        {'R', 'N', 'B', 'Q', 'K', 'B', 'N', 'R'}
    };
    
    memcpy(board, initialSetup, sizeof(board));
}

void displayBoard() {
    printf("\n  a b c d e f g h\n");
    printf(" +-----------------+\n");
    for (int i = 0; i < SIZE; i++) {
        printf("%d| ", 8 - i);
        for (int j = 0; j < SIZE; j++) {
            printf("%c ", board[i][j]);
        }
        printf("|\n");
    }
    printf(" +-----------------+\n");
    printf("\n");
}

int convertPosition(char *pos, int *x, int *y) {
    if (strlen(pos) < 3) return 0;  // Invalid Input
    int col = pos[0] - 'a';
    int row = 8 - (pos[1] - '0');
    
    if (col < 0 || col >= SIZE || row < 0 || row >= SIZE) return 0;  // Out of bounds
    *x = row;
    *y = col;
    return 1;
}

int isValidMove(char piece, int startX, int startY, int endX, int endY) {
    // Just a very simplistic valid move check
    return (startX != endX || startY != endY) && (piece != ' '); 
}

void movePiece(int startX, int startY, int endX, int endY) {
    board[endX][endY] = board[startX][startY];
    board[startX][startY] = ' ';
}