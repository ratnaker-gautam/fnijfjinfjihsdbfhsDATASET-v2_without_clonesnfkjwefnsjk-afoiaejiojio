//Falcon-180B DATASET v1.0 Category: Sudoku solver ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define N 9
#define M 9
#define MAX_TRIES 1000

int board[N][M];
int tries = 0;

void print_board() {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < M; j++) {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }
}

int is_valid(int x, int y, int num) {
    int i, j;
    for (i = 0; i < N; i++) {
        if (board[i][y] == num)
            return 0;
    }
    for (j = 0; j < M; j++) {
        if (board[x][j] == num)
            return 0;
    }
    int box_x = (x / 3) * 3;
    int box_y = (y / 3) * 3;
    for (i = box_x; i < box_x + 3; i++) {
        for (j = box_y; j < box_y + 3; j++) {
            if (board[i][j] == num)
                return 0;
        }
    }
    return 1;
}

int find_empty() {
    int i, j;
    for (i = 0; i < N; i++) {
        for (j = 0; j < M; j++) {
            if (board[i][j] == 0)
                return 1;
        }
    }
    return 0;
}

int backtrack() {
    int x, y;
    if (!find_empty())
        return 1;
    x = rand() % N;
    y = rand() % M;
    while (!is_valid(x, y, board[x][y] + 1)) {
        x = rand() % N;
        y = rand() % M;
    }
    board[x][y]++;
    if (backtrack())
        return 1;
    board[x][y]--;
    return 0;
}

int main() {
    srand(time(NULL));
    int i, j;
    for (i = 0; i < N; i++) {
        for (j = 0; j < M; j++) {
            board[i][j] = rand() % 9 + 1;
        }
    }
    print_board();
    if (!backtrack()) {
        printf("No solution found.\n");
        return 1;
    }
    print_board();
    return 0;
}