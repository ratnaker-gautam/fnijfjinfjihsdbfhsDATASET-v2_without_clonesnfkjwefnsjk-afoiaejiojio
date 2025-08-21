//Falcon-180B DATASET v1.0 Category: Sudoku solver ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define SIZE 9
#define NUM_THREADS 9

int board[SIZE][SIZE];
int solutions[SIZE][SIZE];
int num_solutions = 0;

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

void solve_row(int row) {
    int i, j, num;
    for (i = 0; i < SIZE; i++) {
        num = 1;
        while (board[row][i]!= 0 && board[row][i]!= num) {
            num++;
        }
        if (num > SIZE) {
            return;
        }
        board[row][i] = num;
        solutions[num_solutions][row] = num;
        if (row == SIZE - 1) {
            num_solutions++;
        } else {
            solve_row(row + 1);
        }
    }
}

void *solve_thread(void *param) {
    int row = *(int *) param;
    solve_row(row);
    pthread_exit(0);
}

int main() {
    int i, j;
    init_board();
    printf("Enter the starting solution:\n");
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            scanf("%d", &board[i][j]);
        }
    }
    printf("Starting solution:\n");
    print_board();
    pthread_t threads[NUM_THREADS];
    int rows[NUM_THREADS];
    for (i = 0; i < SIZE; i++) {
        rows[i] = i;
    }
    for (i = 0; i < NUM_THREADS; i++) {
        pthread_create(&threads[i], NULL, solve_thread, &rows[i]);
    }
    for (i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }
    printf("Solutions:\n");
    for (i = 0; i < num_solutions; i++) {
        print_board();
    }
    return 0;
}