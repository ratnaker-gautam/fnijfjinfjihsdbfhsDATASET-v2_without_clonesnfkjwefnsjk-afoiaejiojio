//Falcon-180B DATASET v1.0 Category: Table Game ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#define SIZE 10
#define PLAYERS 2

void drawBoard(int board[SIZE][SIZE]) {
    int i, j;
    for(i=0; i<SIZE; i++) {
        for(j=0; j<SIZE; j++) {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }
}

void initializeBoard(int board[SIZE][SIZE]) {
    int i, j;
    for(i=0; i<SIZE; i++) {
        for(j=0; j<SIZE; j++) {
            board[i][j] = 0;
        }
    }
}

int checkForWin(int board[SIZE][SIZE]) {
    int i, j, count = 0;
    for(i=0; i<SIZE; i++) {
        for(j=0; j<SIZE; j++) {
            if(board[i][j] == 1) {
                count++;
            }
        }
    }
    return count;
}

int main() {
    int board[SIZE][SIZE];
    int i, j, player = 1, choice, count = 0;
    srand(time(NULL));
    initializeBoard(board);
    while(count!= 5) {
        system("clear");
        printf("Player %d's turn\n", player);
        drawBoard(board);
        printf("Enter your move (row, column): ");
        scanf("%d %d", &i, &j);
        if(board[i-1][j-1] == 0) {
            board[i-1][j-1] = player;
            count = checkForWin(board);
        } else {
            printf("Invalid move. Try again.\n");
        }
        player = (player == 1)? 2 : 1;
    }
    printf("\nPlayer %d wins!\n", player);
    return 0;
}