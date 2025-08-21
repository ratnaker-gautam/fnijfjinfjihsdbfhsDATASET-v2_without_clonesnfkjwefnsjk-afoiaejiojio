//Falcon-180B DATASET v1.0 Category: Tic Tac Toe AI ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BOARD_SIZE 3
#define EMPTY '.'
#define PLAYER_X 'X'
#define PLAYER_O 'O'
#define WIN 1
#define LOSE -1
#define DRAW 0

void drawBoard(char board[BOARD_SIZE][BOARD_SIZE]) {
    int i, j;
    for(i = 0; i < BOARD_SIZE; i++) {
        for(j = 0; j < BOARD_SIZE; j++) {
            printf("%c ", board[i][j]);
        }
        printf("\n");
    }
}

int checkWin(char board[BOARD_SIZE][BOARD_SIZE]) {
    int i, j;

    // Check rows
    for(i = 0; i < BOARD_SIZE; i++) {
        if(board[i][0]!= EMPTY && board[i][0] == board[i][1] && board[i][1] == board[i][2]) {
            return WIN;
        }
    }

    // Check columns
    for(j = 0; j < BOARD_SIZE; j++) {
        if(board[0][j]!= EMPTY && board[0][j] == board[1][j] && board[1][j] == board[2][j]) {
            return WIN;
        }
    }

    // Check diagonals
    if(board[0][0]!= EMPTY && board[0][0] == board[1][1] && board[1][1] == board[2][2]) {
        return WIN;
    }
    if(board[0][2]!= EMPTY && board[0][2] == board[1][1] && board[1][1] == board[2][0]) {
        return WIN;
    }

    return DRAW;
}

int main() {
    srand(time(NULL));
    char board[BOARD_SIZE][BOARD_SIZE];
    int player = 1;
    int choice;

    // Initialize board
    for(int i = 0; i < BOARD_SIZE; i++) {
        for(int j = 0; j < BOARD_SIZE; j++) {
            board[i][j] = EMPTY;
        }
    }

    // Main game loop
    while(1) {
        system("clear");
        drawBoard(board);
        printf("\nPlayer %d's turn.\n", player);

        // Get player input
        choice = rand() % BOARD_SIZE;
        int row = 0;
        int col = 0;
        while(row == 0 || col == 0 || board[row][col]!= EMPTY) {
            row = rand() % BOARD_SIZE;
            col = rand() % BOARD_SIZE;
        }
        board[row][col] = (player == 1)? PLAYER_X : PLAYER_O;

        // Check for win condition
        int result = checkWin(board);
        if(result == WIN) {
            printf("\nPlayer %d wins!\n", player);
            break;
        } else if(result == LOSE) {
            printf("\nPlayer %d loses...\n", player);
            break;
        }

        // Switch player
        player = (player == 1)? 2 : 1;
    }

    return 0;
}