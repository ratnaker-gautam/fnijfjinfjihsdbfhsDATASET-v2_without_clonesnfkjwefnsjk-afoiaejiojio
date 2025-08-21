//GPT-4o-mini DATASET v1.0 Category: Checkers Game ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>

#define BOARD_SIZE 8

// Function prototypes
void initializeBoard(char board[BOARD_SIZE][BOARD_SIZE]);
void printBoard(const char board[BOARD_SIZE][BOARD_SIZE]);
int isValidMove(char board[BOARD_SIZE][BOARD_SIZE], int startRow, int startCol, int endRow, int endCol, char player);
int makeMove(char board[BOARD_SIZE][BOARD_SIZE], int startRow, int startCol, int endRow, int endCol);
int checkWin(char board[BOARD_SIZE][BOARD_SIZE]);

int main() {
    char board[BOARD_SIZE][BOARD_SIZE];
    initializeBoard(board);
    printBoard(board);

    int turn = 0;
    char currentPlayer = 'B'; // 'B' for Black, 'R' for Red

    while (1) {
        printf("Current player: %c\n", currentPlayer);
        int startRow, startCol, endRow, endCol;

        printf("Enter your move (startRow startCol endRow endCol): ");
        scanf("%d %d %d %d", &startRow, &startCol, &endRow, &endCol);

        if (makeMove(board, startRow, startCol, endRow, endCol) == 0) {
            printf("Invalid move! Try again.\n");
        } else {
            printBoard(board);
            turn++;
            if (checkWin(board)) {
                printf("Player %c wins!\n", currentPlayer);
                break;
            }
            currentPlayer = (currentPlayer == 'B') ? 'R' : 'B'; // Switch player
        }
    }
    return 0;
}

void initializeBoard(char board[BOARD_SIZE][BOARD_SIZE]) {
    // Set up the board
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            board[i][j] = ' ';
        }
    }
    
    // Place the pieces for the players
    for (int i = 0; i < 3; i++) {
        for (int j = (i % 2); j < BOARD_SIZE; j += 2) {
            board[i][j] = 'B';
        }
    }
    for (int i = 5; i < 8; i++) {
        for (int j = (i % 2); j < BOARD_SIZE; j += 2) {
            board[i][j] = 'R';
        }
    }
}

void printBoard(const char board[BOARD_SIZE][BOARD_SIZE]) {
    printf("  0 1 2 3 4 5 6 7\n");
    for (int i = 0; i < BOARD_SIZE; i++) {
        printf("%d ", i);
        for (int j = 0; j < BOARD_SIZE; j++) {
            printf("%c ", board[i][j]);
        }
        printf("\n");
    }
    printf("\n");
}

int isValidMove(char board[BOARD_SIZE][BOARD_SIZE], int startRow, int startCol, int endRow, int endCol, char player) {
    if (startRow < 0 || startRow >= BOARD_SIZE || startCol < 0 || startCol >= BOARD_SIZE ||
        endRow < 0 || endRow >= BOARD_SIZE || endCol < 0 || endCol >= BOARD_SIZE) {
        return 0;
    }
    
    if (board[startRow][startCol] != player || board[endRow][endCol] != ' ') {
        return 0;
    }
    
    int direction = (player == 'B') ? 1 : -1; // Move direction for players
    if (endRow == startRow + direction && 
        (endCol == startCol + 1 || endCol == startCol - 1)) {
        return 1; // Simple move
    }
    
    // Capture move
    if (endRow == startRow + 2 * direction) {
        int midCol = (startCol + endCol) / 2;
        int midRow = startRow + direction;
        
        if (board[midRow][midCol] != ' ' && 
            board[midRow][midCol] != player) {
            return 1; // Valid capture move
        }
    }
    
    return 0;
}

int makeMove(char board[BOARD_SIZE][BOARD_SIZE], int startRow, int startCol, int endRow, int endCol) {
    char player = board[startRow][startCol];
    if (isValidMove(board, startRow, startCol, endRow, endCol, player)) {
        board[endRow][endCol] = player; // Move player piece
        board[startRow][startCol] = ' '; // Empty the start position

        // Capture logic
        if (endRow == startRow + 2 * (player == 'B' ? 1 : -1)) {
            int midRow = (startRow + endRow) / 2;
            int midCol = (startCol + endCol) / 2;
            board[midRow][midCol] = ' '; // Remove the captured piece
        }
        return 1; // Move was successful
    }
    return 0; // Move was invalid
}

int checkWin(char board[BOARD_SIZE][BOARD_SIZE]) {
    int blackCount = 0, redCount = 0;
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (board[i][j] == 'B') {
                blackCount++;
            } else if (board[i][j] == 'R') {
                redCount++;
            }
        }
    }
    if (blackCount == 0) return 1; // Red wins
    if (redCount == 0) return 1; // Black wins
    return 0; // No win yet
}