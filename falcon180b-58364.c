//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <pthread.h>

#define WIDTH 50
#define HEIGHT 50
#define ALIVE 1
#define DEAD 0
#define NUM_THREADS 4

int board[WIDTH][HEIGHT];
pthread_mutex_t mutex;

void init_board() {
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            board[i][j] = DEAD;
        }
    }
}

void *thread_func(void *arg) {
    int x = *(int *) arg;
    int y = 0;
    int count = 0;
    while (y < HEIGHT) {
        pthread_mutex_lock(&mutex);
        count = 0;
        for (int i = 0; i < WIDTH; i++) {
            if (board[i][y] == ALIVE) {
                count++;
            }
        }
        pthread_mutex_unlock(&mutex);
        if (count == 3 || count == 2 && board[x][y] == ALIVE) {
            board[x][y] = ALIVE;
        } else {
            board[x][y] = DEAD;
        }
        y++;
    }
}

int main() {
    srand(time(NULL));
    init_board();
    pthread_t threads[NUM_THREADS];
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_create(&threads[i], NULL, thread_func, (void *) i);
    }
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }
    return 0;
}