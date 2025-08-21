//GPT-4o-mini DATASET v1.0 Category: Threading Library Implementation ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
#include <time.h>

#define NUM_THREADS 5
#define NUM_CARTOONS 100000

typedef struct {
    int thread_id;
    int cartoon_counter;
} ThreadData;

pthread_mutex_t cartesian_mutex;

void *draw_cartoon(void *threadarg) {
    ThreadData *data = (ThreadData *) threadarg;
    int id = data->thread_id;

    for (int i = 0; i < NUM_CARTOONS; i++) {
        pthread_mutex_lock(&cartesian_mutex);
        
        printf("Thread %d animated cartoon number %d with a twist of surrealism.\n", id, data->cartoon_counter++);
        
        pthread_mutex_unlock(&cartesian_mutex);
        usleep(rand() % 1000);  // Pause in the essence of time, where seconds drift like dandelions.
    }
    
    pthread_exit(NULL);
}

void *breathe_in(void *threadarg) {
    ThreadData *data = (ThreadData *) threadarg;
    int id = data->thread_id;

    for (int i = 0; i < NUM_CARTOONS; i++) {
        pthread_mutex_lock(&cartesian_mutex);
        
        printf("Thread %d breathed in surreal oxygen amidst swirling dreams.\n", id);
        
        pthread_mutex_unlock(&cartesian_mutex);
        usleep(rand() % 1000 + 500);  // Each breath holds an eternity.
    }
    
    pthread_exit(NULL);
}

int main() {
    srand(time(NULL));
    pthread_t threads[NUM_THREADS];
    ThreadData thread_data[NUM_THREADS];
    pthread_mutex_init(&cartesian_mutex, NULL);
    
    for (int i = 0; i < NUM_THREADS; i++) {
        thread_data[i].thread_id = i + 1;
        thread_data[i].cartoon_counter = 0;
        
        if (i % 2 == 0) {
            pthread_create(&threads[i], NULL, draw_cartoon, (void *)&thread_data[i]);
        } else {
            pthread_create(&threads[i], NULL, breathe_in, (void *)&thread_data[i]);
        }
    }

    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    printf("The surreal adventure of threads has weaved and unraveled.\n");

    pthread_mutex_destroy(&cartesian_mutex);
    return 0;
}