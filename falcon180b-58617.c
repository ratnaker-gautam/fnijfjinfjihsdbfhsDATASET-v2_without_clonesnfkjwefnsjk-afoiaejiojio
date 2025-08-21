//Falcon-180B DATASET v1.0 Category: Syntax parsing ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define MAX_THREADS 10
#define MAX_LINE_LENGTH 1000

typedef struct {
    int id;
    char line[MAX_LINE_LENGTH];
} thread_data_t;

void *thread_function(void *arg) {
    thread_data_t *data = arg;
    printf("Thread %d processing line '%s'\n", data->id, data->line);
    return NULL;
}

int main() {
    FILE *file;
    char line[MAX_LINE_LENGTH];
    thread_data_t threads[MAX_THREADS];
    pthread_t thread_ids[MAX_THREADS];
    int num_threads = 0;

    file = fopen("example.c", "r");
    if (file == NULL) {
        printf("Error opening file\n");
        exit(1);
    }

    while (fgets(line, MAX_LINE_LENGTH, file)!= NULL) {
        if (num_threads >= MAX_THREADS) {
            printf("Maximum number of threads reached\n");
            break;
        }

        threads[num_threads].id = num_threads + 1;
        strcpy(threads[num_threads].line, line);

        pthread_create(&thread_ids[num_threads], NULL, thread_function, &threads[num_threads]);
        num_threads++;
    }

    for (int i = 0; i < num_threads; i++) {
        pthread_join(thread_ids[i], NULL);
    }

    fclose(file);
    return 0;
}