//Falcon-180B DATASET v1.0 Category: System boot optimizer ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>

#define NUM_THREADS 4
#define MAX_LINE_SIZE 100

struct thread_data {
    int thread_id;
    FILE *file;
};

void *thread_func(void *arg) {
    struct thread_data *data = (struct thread_data *) arg;
    char line[MAX_LINE_SIZE];
    int count = 0;

    while (fgets(line, MAX_LINE_SIZE, data->file)!= NULL) {
        count++;
        printf("Thread %d processed line %d: %s", data->thread_id, count, line);
    }

    return NULL;
}

int main() {
    FILE *file;
    char filename[50] = "large_file.txt";
    pthread_t threads[NUM_THREADS];
    struct thread_data thread_data[NUM_THREADS];

    file = fopen(filename, "r");
    if (file == NULL) {
        printf("Error opening file\n");
        exit(1);
    }

    for (int i = 0; i < NUM_THREADS; i++) {
        thread_data[i].thread_id = i + 1;
        thread_data[i].file = file;
        pthread_create(&threads[i], NULL, thread_func, (void *)&thread_data[i]);
    }

    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    fclose(file);
    return 0;
}