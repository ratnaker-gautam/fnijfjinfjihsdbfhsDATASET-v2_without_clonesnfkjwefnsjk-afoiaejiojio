//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <pthread.h>

#define HEIGHT 50
#define WIDTH 50
#define THREADS 4

int board[HEIGHT][WIDTH];
int next_board[HEIGHT][WIDTH];
int num_threads;
int thread_id;
pthread_mutex_t mutex;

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

void *thread_func(void *arg) {
    int start_row = HEIGHT / THREADS * thread_id;
    int end_row = (thread_id == THREADS - 1)? HEIGHT : HEIGHT / THREADS * (thread_id + 1);

    for (int i = start_row; i < end_row; i++) {
        pthread_mutex_lock(&mutex);
        for (int j = 0; j < WIDTH; j++) {
            int count = 0;
            for (int k = -1; k <= 1; k++) {
                for (int l = -1; l <= 1; l++) {
                    count += board[(i + k) % HEIGHT][(j + l) % WIDTH];
                }
            }
            next_board[i][j] = (board[i][j] == 1 && count == 2) ||
                                (board[i][j] == 1 && count == 3) ||
                                (board[i][j] == 0 && count == 3);
        }
        pthread_mutex_unlock(&mutex);
    }

    return NULL;
}

int main() {
    srand(time(NULL));
    init_board();

    pthread_t threads[THREADS];
    pthread_mutex_init(&mutex, NULL);

    num_threads = THREADS;
    for (int i = 0; i < num_threads; i++) {
        thread_id = i;
        pthread_create(&threads[i], NULL, thread_func, NULL);
    }

    for (int i = 0; i < num_threads; i++) {
        pthread_join(threads[i], NULL);
    }

    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            board[i][j] = next_board[i][j];
        }
    }

    print_board();

    return 0;
}