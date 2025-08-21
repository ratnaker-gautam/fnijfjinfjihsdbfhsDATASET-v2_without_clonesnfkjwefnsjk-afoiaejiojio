//Falcon-180B DATASET v1.0 Category: File handling ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define NUM_THREADS 5

struct thread_data {
    int thread_id;
    FILE *file_ptr;
};

void *thread_function(void *arg) {
    struct thread_data *data = (struct thread_data *) arg;
    char buffer[100];
    int bytes_read;

    fprintf(data->file_ptr, "Thread %d is writing to the file\n", data->thread_id);
    for (int i = 0; i < 10; i++) {
        sprintf(buffer, "Thread %d wrote this line %d times\n", data->thread_id, i + 1);
        bytes_read = fwrite(buffer, sizeof(char), strlen(buffer), data->file_ptr);
    }

    return NULL;
}

int main() {
    FILE *file_ptr;
    pthread_t threads[NUM_THREADS];
    struct thread_data thread_data[NUM_THREADS];

    file_ptr = fopen("example.txt", "w");
    if (file_ptr == NULL) {
        fprintf(stderr, "Error opening file\n");
        exit(1);
    }

    for (int i = 0; i < NUM_THREADS; i++) {
        thread_data[i].thread_id = i + 1;
        thread_data[i].file_ptr = file_ptr;
        pthread_create(&threads[i], NULL, thread_function, &thread_data[i]);
    }

    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    fclose(file_ptr);

    return 0;
}