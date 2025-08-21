//Falcon-180B DATASET v1.0 Category: Tic Tac Toe AI ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 3

void draw_board(char board[SIZE][SIZE]) {
    int i, j;
    for(i = 0; i < SIZE; i++) {
        for(j = 0; j < SIZE; j++) {
            printf("%c ", board[i][j]);
        }
        printf("\n");
    }
}

int check_win(char board[SIZE][SIZE]) {
    int i;

    // Check rows
    for(i = 0; i < SIZE; i++) {
        if(board[i][0] == board[i][1] && board[i][1] == board[i][2]) {
            return 1;
        }
    }

    // Check columns
    for(i = 0; i < SIZE; i++) {
        if(board[0][i] == board[1][i] && board[1][i] == board[2][i]) {
            return 1;
        }
    }

    // Check diagonals
    if(board[0][0] == board[1][1] && board[1][1] == board[2][2]) {
        return 1;
    }

    if(board[0][2] == board[1][1] && board[1][1] == board[2][0]) {
        return 1;
    }

    return 0;
}

int main() {
    char board[SIZE][SIZE];
    int i, j, player = 1;

    // Initialize board
    for(i = 0; i < SIZE; i++) {
        for(j = 0; j < SIZE; j++) {
            board[i][j] = '-';
        }
    }

    // Start game loop
    while(1) {
        // Draw board
        draw_board(board);

        // Check for winner
        if(check_win(board)) {
            printf("Player %d wins!\n", player);
            break;
        }

        // Check for tie
        int empty_cells = 0;
        for(i = 0; i < SIZE; i++) {
            for(j = 0; j < SIZE; j++) {
                if(board[i][j] == '-') {
                    empty_cells++;
                }
            }
        }

        if(empty_cells == 0) {
            printf("Tie game.\n");
            break;
        }

        // Change player
        player =!player;

        // Get input
        int x, y;
        printf("Player %d's turn:\n", player);
        scanf("%d %d", &x, &y);

        // Validate input
        if(x < 0 || x >= SIZE || y < 0 || y >= SIZE || board[x][y]!= '-') {
            printf("Invalid move.\n");
            continue;
        }

        // Update board
        board[x][y] = (player == 1)? 'X' : 'O';
    }

    return 0;
}