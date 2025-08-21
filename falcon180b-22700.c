//Falcon-180B DATASET v1.0 Category: Pixel Art Generator ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <pthread.h>

#define WIDTH 800
#define HEIGHT 600
#define NUM_THREADS 4

pthread_mutex_t mutex;
int shared_x, shared_y;

void *thread_func(void *arg) {
    int thread_id = *(int *) arg;
    int start_x = thread_id * WIDTH / NUM_THREADS;
    int end_x = (thread_id + 1) * WIDTH / NUM_THREADS;

    for (int x = start_x; x < end_x; x++) {
        pthread_mutex_lock(&mutex);
        shared_x = x;
        shared_y = rand() % HEIGHT;
        pthread_mutex_unlock(&mutex);

        printf("Thread %d is drawing pixel at (%d, %d)\n", thread_id, x, shared_y);
        fflush(stdout);

        usleep(100000); // Sleep for a short time to simulate drawing
    }

    return NULL;
}

int main() {
    pthread_t threads[NUM_THREADS];
    int ids[NUM_THREADS];
    srand(time(NULL));

    pthread_mutex_init(&mutex, NULL);

    for (int i = 0; i < NUM_THREADS; i++) {
        ids[i] = i;
        pthread_create(&threads[i], NULL, thread_func, &ids[i]);
    }

    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    pthread_mutex_destroy(&mutex);

    return 0;
}