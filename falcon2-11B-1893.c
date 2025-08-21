//Falcon2-11B DATASET v1.0 Category: Image Classification system ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>

#define MAX_THREADS 4

typedef struct {
    int thread_id;
    char* image_name;
} thread_data;

void* classify_image(void* args) {
    thread_data* data = (thread_data*)args;
    int thread_id = data->thread_id;
    char* image_name = data->image_name;

    // Do image classification here
    printf("Classifying image %s (thread %d)\n", image_name, thread_id);

    // Simulate some processing time
    sleep(1);

    return NULL;
}

int main() {
    pthread_t threads[MAX_THREADS];
    thread_data data[MAX_THREADS];

    int num_threads = 4;

    for (int i = 0; i < num_threads; i++) {
        data[i].thread_id = i;
        data[i].image_name = "image" + i;

        if (pthread_create(&threads[i], NULL, classify_image, &data[i])!= 0) {
            printf("Error creating thread %d\n", i);
            return 1;
        }
    }

    for (int i = 0; i < num_threads; i++) {
        if (pthread_join(threads[i], NULL)!= 0) {
            printf("Error joining thread %d\n", i);
            return 1;
        }
    }

    return 0;
}