//Falcon-180B DATASET v1.0 Category: Graph Coloring Problem ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>
#include <time.h>

#define N 9
#define M 4
#define MAX_COLOR 6

int graph[N][N];
int color[N][N];
int result[N][N];
int count;

sem_t mutex;

void init() {
    int i, j;
    for (i = 0; i < N; i++) {
        for (j = 0; j < N; j++) {
            graph[i][j] = i * N + j;
        }
    }
    count = 0;
}

void print_result() {
    int i, j;
    for (i = 0; i < N; i++) {
        for (j = 0; j < N; j++) {
            printf("%d ", result[i][j]);
        }
        printf("\n");
    }
}

void *thread_func(void *param) {
    int i, j, k, color_num;
    int row = *(int *) param;

    for (i = 0; i < N; i++) {
        if (graph[row][i]!= 0) {
            color_num = 1;
            while (color[row][i] == color_num || color[i][row] == color_num) {
                color_num++;
                if (color_num > MAX_COLOR) {
                    sem_post(&mutex);
                    return NULL;
                }
            }
            color[row][i] = color_num;
            color[i][row] = color_num;
            count++;
        }
    }

    if (count == M * N) {
        sem_post(&mutex);
        return NULL;
    }

    sem_post(&mutex);
    return NULL;
}

int main() {
    int i, j, k;
    pthread_t threads[N];
    int row;

    srand(time(NULL));
    init();

    for (i = 0; i < N; i++) {
        for (j = 0; j < N; j++) {
            result[i][j] = 0;
        }
    }

    sem_init(&mutex, 0, 1);

    for (i = 0; i < N; i++) {
        pthread_create(&threads[i], NULL, thread_func, (void *) &i);
    }

    for (i = 0; i < N; i++) {
        pthread_join(threads[i], NULL);
    }

    print_result();

    return 0;
}