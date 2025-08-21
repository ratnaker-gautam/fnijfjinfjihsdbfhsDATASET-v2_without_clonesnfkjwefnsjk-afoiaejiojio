//Falcon-180B DATASET v1.0 Category: Image Editor ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define MAX_THREADS 10
#define MAX_ROWS 1000
#define MAX_COLS 1000

// Image data
int image[MAX_ROWS][MAX_COLS];

// Mutex for thread synchronization
pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;

// Thread data
struct thread_data {
    int row;
    int col;
    int value;
};

void *thread_func(void *arg) {
    struct thread_data *data = arg;

    // Lock mutex
    pthread_mutex_lock(&mutex);

    // Set pixel value
    image[data->row][data->col] = data->value;

    // Unlock mutex
    pthread_mutex_unlock(&mutex);

    return NULL;
}

int main() {
    int num_threads;
    pthread_t threads[MAX_THREADS];
    struct thread_data thread_data[MAX_THREADS];

    // Initialize random pixel values
    for (int i = 0; i < MAX_ROWS; i++) {
        for (int j = 0; j < MAX_COLS; j++) {
            image[i][j] = rand() % 256;
        }
    }

    // Prompt user for number of threads
    printf("Enter number of threads: ");
    scanf("%d", &num_threads);

    // Create threads
    for (int i = 0; i < num_threads; i++) {
        int row = rand() % MAX_ROWS;
        int col = rand() % MAX_COLS;
        int value = rand() % 256;

        thread_data[i].row = row;
        thread_data[i].col = col;
        thread_data[i].value = value;

        pthread_create(&threads[i], NULL, thread_func, &thread_data[i]);
    }

    // Join threads
    for (int i = 0; i < num_threads; i++) {
        pthread_join(threads[i], NULL);
    }

    // Print image data
    for (int i = 0; i < MAX_ROWS; i++) {
        for (int j = 0; j < MAX_COLS; j++) {
            printf("%d ", image[i][j]);
        }
        printf("\n");
    }

    return 0;
}