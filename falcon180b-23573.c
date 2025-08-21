//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <pthread.h>

#define WIDTH 50
#define HEIGHT 50
#define THREADS_COUNT 8

int board[HEIGHT][WIDTH];
pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;

void init_board() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            board[i][j] = rand() % 2;
        }
    }
}

void print_board() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }
}

void *thread_func(void *param) {
    int row = *(int *) param;
    int col = 0;
    int count = 0;

    while (1) {
        pthread_mutex_lock(&mutex);
        count = 0;
        for (int i = -1; i <= 1; i++) {
            for (int j = -1; j <= 1; j++) {
                int x = row + i;
                int y = col + j;
                if (x >= 0 && x < HEIGHT && y >= 0 && y < WIDTH) {
                    count += board[x][y];
                }
            }
        }
        board[row][col] = count == 3 || (count == 2 && board[row][col])? 1 : 0;
        pthread_mutex_unlock(&mutex);

        col++;
        if (col == WIDTH) {
            col = 0;
            row++;
            if (row == HEIGHT) {
                row = 0;
            }
        }
    }

    return NULL;
}

int main() {
    srand(time(NULL));
    init_board();

    pthread_t threads[THREADS_COUNT];

    for (int i = 0; i < THREADS_COUNT; i++) {
        pthread_create(&threads[i], NULL, thread_func, (void *) &i);
    }

    for (int i = 0; i < THREADS_COUNT; i++) {
        pthread_join(threads[i], NULL);
    }

    print_board();

    return 0;
}