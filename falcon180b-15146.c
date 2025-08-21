//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <pthread.h>

#define NUM_THREADS 4
#define NUM_ROWS 10
#define NUM_COLS 10

int weather_grid[NUM_ROWS][NUM_COLS];
pthread_mutex_t lock;

void init_weather() {
    int i, j;
    srand(time(NULL));
    for(i = 0; i < NUM_ROWS; i++) {
        for(j = 0; j < NUM_COLS; j++) {
            weather_grid[i][j] = rand() % 3;
        }
    }
}

void update_weather(int row, int col) {
    int sum = 0;
    int i, j;
    for(i = -1; i <= 1; i++) {
        for(j = -1; j <= 1; j++) {
            sum += weather_grid[(row + i + NUM_ROWS) % NUM_ROWS][(col + j + NUM_COLS) % NUM_COLS];
        }
    }
    if(sum < 2) {
        weather_grid[row][col] = 1;
    } else if(sum > 3) {
        weather_grid[row][col] = 0;
    }
}

void *thread_func(void *param) {
    int id = *((int *)param);
    int row = id / NUM_COLS;
    int col = id % NUM_COLS;
    while(1) {
        pthread_mutex_lock(&lock);
        update_weather(row, col);
        pthread_mutex_unlock(&lock);
        sleep(1);
    }
    return NULL;
}

int main() {
    int i, j;
    pthread_t threads[NUM_THREADS];
    init_weather();
    pthread_mutex_init(&lock, NULL);
    for(i = 0; i < NUM_THREADS; i++) {
        pthread_create(&threads[i], NULL, thread_func, (void *)i);
    }
    for(i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }
    for(i = 0; i < NUM_ROWS; i++) {
        for(j = 0; j < NUM_COLS; j++) {
            printf("%d ", weather_grid[i][j]);
        }
        printf("\n");
    }
    return 0;
}