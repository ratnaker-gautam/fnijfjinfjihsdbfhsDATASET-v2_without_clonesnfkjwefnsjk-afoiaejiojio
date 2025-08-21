//Falcon-180B DATASET v1.0 Category: Sudoku solver ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 9

int board[SIZE][SIZE];
int row[SIZE];
int col[SIZE];
int box[3][3];
int start_time, end_time;

void init_board() {
    int i, j;
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            board[i][j] = 0;
        }
    }
}

void print_board() {
    int i, j;
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }
}

void init_arrays() {
    int i, j;
    for (i = 0; i < SIZE; i++) {
        row[i] = 0;
        col[i] = 0;
    }
    for (i = 0; i < 3; i++) {
        for (j = 0; j < 3; j++) {
            box[i][j] = 0;
        }
    }
}

int is_valid(int x, int y, int num) {
    int i, j;
    for (i = 0; i < SIZE; i++) {
        if (board[i][y] == num)
            return 0;
    }
    for (j = 0; j < SIZE; j++) {
        if (board[x][j] == num)
            return 0;
    }
    i = (x / 3) * 3;
    j = (y / 3) * 3;
    for (int k = i; k < i + 3; k++) {
        for (int l = j; l < j + 3; l++) {
            if (board[k][l] == num)
                return 0;
        }
    }
    return 1;
}

void solve_board() {
    int i, j, num, count = 0;
    while (count < SIZE * SIZE) {
        i = rand() % SIZE;
        j = rand() % SIZE;
        if (board[i][j] == 0) {
            num = 1;
            while (!is_valid(i, j, num)) {
                num++;
            }
            board[i][j] = num;
            row[i]++;
            col[j]++;
            box[(i / 3) * 3][(j / 3) * 3]++;
            count++;
        }
    }
}

void print_solution() {
    int i, j;
    printf("\nSolution:\n");
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));
    init_board();
    init_arrays();
    solve_board();
    print_board();
    print_solution();
    end_time = time(NULL) - start_time;
    printf("\nExecution time: %d seconds\n", end_time);
    return 0;
}