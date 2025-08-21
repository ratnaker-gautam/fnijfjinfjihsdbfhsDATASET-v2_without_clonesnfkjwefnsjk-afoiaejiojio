//Falcon-180B DATASET v1.0 Category: Table Game ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#define SIZE 10

void print_board(int board[SIZE][SIZE]) {
    int i, j;
    for(i = 0; i < SIZE; i++) {
        for(j = 0; j < SIZE; j++) {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }
}

void initialize_board(int board[SIZE][SIZE]) {
    int i, j;
    for(i = 0; i < SIZE; i++) {
        for(j = 0; j < SIZE; j++) {
            board[i][j] = 0;
        }
    }
}

int check_win(int board[SIZE][SIZE]) {
    int i, j, count = 0;
    for(i = 0; i < SIZE; i++) {
        for(j = 0; j < SIZE; j++) {
            if(board[i][j] == 1) {
                count++;
            }
        }
    }
    if(count == SIZE*SIZE) {
        return 1;
    } else {
        return 0;
    }
}

int check_tie(int board[SIZE][SIZE]) {
    int i, j, count = 0;
    for(i = 0; i < SIZE; i++) {
        for(j = 0; j < SIZE; j++) {
            if(board[i][j]!= 0) {
                count++;
            }
        }
    }
    if(count == SIZE*SIZE) {
        return 1;
    } else {
        return 0;
    }
}

int main() {
    int board[SIZE][SIZE];
    int i, j, player = 1;
    srand(time(NULL));
    initialize_board(board);
    while(1) {
        system("clear");
        print_board(board);
        printf("Player %d's turn\n", player);
        int x, y;
        scanf("%d %d", &x, &y);
        if(player == 1) {
            board[x][y] = 1;
            player = 2;
        } else {
            board[x][y] = 2;
            player = 1;
        }
        if(check_win(board)) {
            printf("Player %d wins!\n", player);
            break;
        } else if(check_tie(board)) {
            printf("Tie game!\n");
            break;
        }
    }
    return 0;
}