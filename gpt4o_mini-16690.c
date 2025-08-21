//GPT-4o-mini DATASET v1.0 Category: Percolation Simulator ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <time.h>
#include <stdbool.h>

#define N 20 // Grid size
#define THREADS 4 // Number of threads

int grid[N][N];
bool visited[N][N];
pthread_mutex_t mutex;

void *percolate(void *arg);
void initialize_grid();
void display_grid();
bool is_percolating(int row, int col);

int main() {
    srand(time(NULL));
    pthread_mutex_init(&mutex, NULL);
    initialize_grid();
    display_grid();

    pthread_t threads[THREADS];
    int thread_ids[THREADS];

    for (int i = 0; i < THREADS; i++) {
        thread_ids[i] = i;
        pthread_create(&threads[i], NULL, percolate, (void *)&thread_ids[i]);
    }

    for (int i = 0; i < THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    printf("\nPercolation check complete.\n");
    display_grid();

    pthread_mutex_destroy(&mutex);
    return 0;
}

void initialize_grid() {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            grid[i][j] = rand() % 2; // Fill grid with random 0s and 1s
            visited[i][j] = false; // Initialize visited array
        }
    }
}

void display_grid() {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            printf("%d ", grid[i][j]);
        }
        printf("\n");
    }
}

void *percolate(void *arg) {
    int thread_id = *(int *)arg;
    int start_row = (N / THREADS) * thread_id;
    int end_row = (N / THREADS) * (thread_id + 1);

    for (int i = start_row; i < end_row; i++) {
        for (int j = 0; j < N; j++) {
            if (grid[i][j] == 1 && !visited[i][j]) {
                is_percolating(i, j);
            }
        }
    }
    return NULL;
}

bool is_percolating(int row, int col) {
    if (row < 0 || row >= N || col < 0 || col >= N || grid[row][col] == 0 || visited[row][col]) {
        return false;
    }

    pthread_mutex_lock(&mutex);
    visited[row][col] = true;
    pthread_mutex_unlock(&mutex);

    if (row == N - 1) {
        printf("Percolating cell found at (%d, %d)\n", row, col);
        return true; // If we reach the bottom row
    }

    // Check adjacent cells (up, down, left, right)
    is_percolating(row - 1, col);
    is_percolating(row + 1, col);
    is_percolating(row, col - 1);
    is_percolating(row, col + 1);

    return true;
}