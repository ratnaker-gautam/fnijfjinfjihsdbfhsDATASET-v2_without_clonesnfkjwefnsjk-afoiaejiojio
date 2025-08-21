//GPT-4o-mini DATASET v1.0 Category: Tic Tac Toe AI ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define SIZE 3
#define EMPTY ' '
#define PLAYER 'X'
#define AI 'O'

void initializeBoard(char board[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; i++)
        for (int j = 0; j < SIZE; j++)
            board[i][j] = EMPTY;
}

void displayBoard(char board[SIZE][SIZE]) {
    printf("\n---- Holo-Display ----\n");
    printf("  1   2   3\n");
    for (int i = 0; i < SIZE; i++) {
        printf("%d ", i + 1);
        for (int j = 0; j < SIZE; j++) {
            printf(" %c ", board[i][j]);
            if (j < SIZE - 1)
                printf("|");
        }
        printf("\n");
        if (i < SIZE - 1) {
            printf("  ---|---|---\n");
        }
    }
    printf("--------------------\n");
}

int checkWinner(char board[SIZE][SIZE], char player) {
    for (int i = 0; i < SIZE; i++) {
        if (board[i][0] == player && board[i][1] == player && board[i][2] == player)
            return 1; // Row check
        if (board[0][i] == player && board[1][i] == player && board[2][i] == player)
            return 1; // Column check
    }
    if (board[0][0] == player && board[1][1] == player && board[2][2] == player)
        return 1; // Diagonal check
    if (board[0][2] == player && board[1][1] == player && board[2][0] == player)
        return 1; // Anti-diagonal check
    return 0;
}

int isBoardFull(char board[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; i++)
        for (int j = 0; j < SIZE; j++)
            if (board[i][j] == EMPTY)
                return 0; // Empty spot found
    return 1; // No empty spots
}

void playerMove(char board[SIZE][SIZE]) {
    int x, y;
    while (1) {
        printf("\nEnter your move (row and column): ");
        scanf("%d %d", &x, &y);
        x--; y--; // convert to 0 index
        if (x >= 0 && x < SIZE && y >= 0 && y < SIZE && board[x][y] == EMPTY) {
            board[x][y] = PLAYER;
            break;
        } else {
            printf("Invalid move. Please try again.\n");
        }
    }
}

int aiMove(char board[SIZE][SIZE]) {
    // Simple AI to block or win
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (board[i][j] == EMPTY) {
                board[i][j] = AI;
                if (checkWinner(board, AI)) {
                    return 1; // AI wins
                }
                board[i][j] = EMPTY; // Undo move
            }
        }
    }
    // Block player
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (board[i][j] == EMPTY) {
                board[i][j] = PLAYER;
                if (checkWinner(board, PLAYER)) {
                    board[i][j] = AI; // Block player
                    return 0;
                }
                board[i][j] = EMPTY; // Undo move
            }
        }
    }
    // Random move if no immediate win/loss
    srand(time(NULL));
    while (1) {
        int x = rand() % SIZE;
        int y = rand() % SIZE;
        if (board[x][y] == EMPTY) {
            board[x][y] = AI;
            break;
        }
    }
    return 0;
}

int main() {
    char board[SIZE][SIZE];
    initializeBoard(board);

    printf("Welcome to Cyberpunk Tic Tac Toe!\n");
    printf("You are PLAYER 'X'. The Netrunner AI is 'O'.\n");

    while (1) {
        displayBoard(board);
        if (checkWinner(board, PLAYER)) {
            displayBoard(board);
            printf("You hacked the system! You win!\n");
            break;
        }
        if (isBoardFull(board)) {
            displayBoard(board);
            printf("No moves left - It's a draw, punk!\n");
            break;
        }

        playerMove(board);
        if (checkWinner(board, PLAYER)) {
            displayBoard(board);
            printf("You hacked the system! You win!\n");
            break;
        }

        if (isBoardFull(board)) {
            displayBoard(board);
            printf("No moves left - It's a draw, punk!\n");
            break;
        }

        aiMove(board);
        if (checkWinner(board, AI)) {
            displayBoard(board);
            printf("The Netrunner has defeated you! Try again, punk!\n");
            break;
        }
    }

    printf("Exiting the Neon District...\n");
    return 0;
}