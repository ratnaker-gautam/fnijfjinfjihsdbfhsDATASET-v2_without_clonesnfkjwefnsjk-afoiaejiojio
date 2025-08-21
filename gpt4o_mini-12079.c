//GPT-4o-mini DATASET v1.0 Category: Text processing ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <unistd.h>

#define MAX_LINE_LENGTH 256
#define NUM_THREADS 4

typedef struct {
    char *filename;
    int thread_id;
} ThreadData;

void *process_line(void *arg) {
    ThreadData *data = (ThreadData *)arg;
    FILE *file = fopen(data->filename, "r");
    if (!file) {
        perror("Error opening file");
        pthread_exit(NULL);
    }

    char line[MAX_LINE_LENGTH];
    int line_count = 0;

    while (fgets(line, sizeof(line), file) != NULL) {
        line_count++;
        if (line_count % NUM_THREADS == data->thread_id) {
            // To simulate some processing, we'll convert the line to uppercase.
            for (int i = 0; line[i]; i++) {
                line[i] = toupper(line[i]);
            }
            printf("Thread %d processed line %d: %s", data->thread_id, line_count, line);
        }
    }

    fclose(file);
    pthread_exit(NULL);
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return EXIT_FAILURE;
    }

    pthread_t threads[NUM_THREADS];
    ThreadData thread_data[NUM_THREADS];

    // Create threads
    for (int i = 0; i < NUM_THREADS; i++) {
        thread_data[i].filename = argv[1];
        thread_data[i].thread_id = i;
        if (pthread_create(&threads[i], NULL, process_line, (void *)&thread_data[i]) != 0) {
            perror("Error creating thread");
            return EXIT_FAILURE;
        }
    }

    // Join threads
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    return EXIT_SUCCESS;
}