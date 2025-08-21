//Falcon-180B DATASET v1.0 Category: Syntax parsing ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>

#define MAX_THREADS 10
#define MAX_LINE_SIZE 100

typedef struct {
    int id;
    char line[MAX_LINE_SIZE];
} ThreadData;

void *thread_function(void *data) {
    ThreadData *thread_data = (ThreadData *) data;
    printf("Thread %d starting...\n", thread_data->id);

    FILE *file = fopen("example.c", "r");
    if (file == NULL) {
        printf("Error opening file.\n");
        exit(1);
    }

    char line[MAX_LINE_SIZE];
    while (fgets(line, MAX_LINE_SIZE, file)!= NULL) {
        strcat(thread_data->line, line);
    }

    fclose(file);

    printf("Thread %d finished.\n", thread_data->id);
    return NULL;
}

int main() {
    pthread_t threads[MAX_THREADS];
    ThreadData thread_data[MAX_THREADS];

    int i;
    for (i = 0; i < MAX_THREADS; i++) {
        thread_data[i].id = i + 1;
        pthread_create(&threads[i], NULL, thread_function, &thread_data[i]);
    }

    for (i = 0; i < MAX_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}