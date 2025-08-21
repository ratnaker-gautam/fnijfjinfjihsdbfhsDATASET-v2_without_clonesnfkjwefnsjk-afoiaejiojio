//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <time.h>

#define SIZE 10

int board[SIZE][SIZE];
int top = 0;
int bottom = SIZE - 1;
int left = 0;
int right = SIZE - 1;

void init() {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            board[i][j] = 0;
        }
    }
    board[0][0] = 1;
}

void print_board() {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }
}

void *percolate(void *arg) {
    int x = *(int *) arg;
    int y = *(int *) arg + SIZE;
    int count = 0;

    while (board[x][y] == 1 && count < 10) {
        board[x][y] = 2;
        count++;
        x++;
        y++;
    }

    if (board[x][y] == 0) {
        board[x][y] = 3;
    }
}

int main() {
    srand(time(NULL));

    init();
    print_board();

    pthread_t threads[10];

    for (int i = 0; i < 10; i++) {
        int x = rand() % SIZE;
        int y = rand() % SIZE;

        pthread_create(&threads[i], NULL, percolate, (void *) &x);
    }

    for (int i = 0; i < 10; i++) {
        pthread_join(threads[i], NULL);
    }

    print_board();

    return 0;
}