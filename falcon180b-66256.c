//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 50
#define NEIGHBOURS 8

int board[SIZE][SIZE];
int next_board[SIZE][SIZE];
int count_neighbours(int x, int y) {
    int count = 0;
    for (int i = -1; i <= 1; i++) {
        for (int j = -1; j <= 1; j++) {
            if ((i!= 0 || j!= 0) && (x + i >= 0 && x + i < SIZE && y + j >= 0 && y + j < SIZE)) {
                count += board[x + i][y + j];
            }
        }
    }
    return count;
}

void game_of_life() {
    srand(time(0));
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            board[i][j] = rand() % 2;
        }
    }

    while (1) {
        for (int i = 0; i < SIZE; i++) {
            for (int j = 0; j < SIZE; j++) {
                int neighbours = count_neighbours(i, j);
                if (board[i][j] == 1 && (neighbours < 2 || neighbours > 3)) {
                    next_board[i][j] = 0;
                } else if (board[i][j] == 0 && neighbours == 3) {
                    next_board[i][j] = 1;
                } else {
                    next_board[i][j] = board[i][j];
                }
            }
        }
        for (int i = 0; i < SIZE; i++) {
            for (int j = 0; j < SIZE; j++) {
                board[i][j] = next_board[i][j];
            }
        }
        system("clear");
        for (int i = 0; i < SIZE; i++) {
            for (int j = 0; j < SIZE; j++) {
                if (board[i][j] == 1) {
                    printf("\033[0;31mX\033[0m");
                } else {
                    printf("\033[0;32m \033[0m");
                }
            }
            printf("\n");
        }
        usleep(100000);
    }
}

int main() {
    game_of_life();
    return 0;
}