//Falcon2-11B DATASET v1.0 Category: Space Invaders Game Clone ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void initBoard(int board[10][10]) {
    for (int i = 0; i < 10; i++) {
        for (int j = 0; j < 10; j++) {
            board[i][j] = '.';
        }
    }
}

int checkWinner(int board[10][10], int size) {
    for (int i = 0; i < size; i++) {
        if (board[0][i] == board[1][i] && board[0][i] == board[2][i] && board[0][i]!= '.') {
            return board[0][i];
        }
    }
    for (int i = 0; i < size; i++) {
        if (board[i][0] == board[i][1] && board[i][0] == board[i][2] && board[i][0]!= '.') {
            return board[i][0];
        }
    }
    if (board[0][0] == board[1][1] && board[0][0] == board[2][2] && board[0][0]!= '.') {
        return board[0][0];
    }
    if (board[0][size - 1] == board[1][size - 2] && board[0][size - 1] == board[2][size - 3] && board[0][size - 1]!= '.') {
        return board[0][size - 1];
    }
    return -1;
}

int playGame(int board[10][10], int size) {
    int player = 0;
    srand(time(0));
    int r, c;
    int turn = 1;
    while (checkWinner(board, size) == -1) {
        if (turn % 2 == 0) {
            printf("Player %d's turn. Enter coordinates (row, col): ", (player + 1) % 2);
            scanf("%d %d", &r, &c);
            if (board[r][c] == '.') {
                board[r][c] = player;
                player = (player + 1) % 2;
                if (turn % 2 == 1) {
                    printf("Invalid move!\n");
                } else {
                    printf("Invalid move!\n");
                }
            } else {
                printf("Invalid move!\n");
            }
        } else {
            r = rand() % size;
            c = rand() % size;
            while (board[r][c]!= '.') {
                r = rand() % size;
                c = rand() % size;
            }
            board[r][c] = (player + 1) % 2;
            player = (player + 1) % 2;
            printf("Computer's move: %d %d\n", r, c);
        }
        turn++;
    }
    printf("Winner: Player %d\n", checkWinner(board, size));
    return 0;
}

int main() {
    int board[10][10] = {{'.', '.', '.', '.', '.', '.', '.', '.', '.', '.'},
                       {'.', '.', '.', '.', '.', '.', '.', '.', '.', '.'},
                       {'.', '.', '.', '.', '.', '.', '.', '.', '.', '.'},
                       {'.', '.', '.', '.', '.', '.', '.', '.', '.', '.'},
                       {'.', '.', '.', '.', '.', '.', '.', '.', '.', '.'},
                       {'.', '.', '.', '.', '.', '.', '.', '.', '.', '.'},
                       {'.', '.', '.', '.', '.', '.', '.', '.', '.', '.'},
                       {'.', '.', '.', '.', '.', '.', '.', '.', '.', '.'},
                       {'.', '.', '.', '.', '.', '.', '.', '.', '.', '.'},
                       {'.', '.', '.', '.', '.', '.', '.', '.', '.', '.'}};
    playGame(board, 10);
    return 0;
}