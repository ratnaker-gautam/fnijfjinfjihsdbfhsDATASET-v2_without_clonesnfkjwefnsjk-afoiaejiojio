//GPT-4o-mini DATASET v1.0 Category: Word Count Tool ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>

#define MAX_THREADS 4
#define BUFFER_SIZE 1024

typedef struct {
    FILE *file;
    long start;
    long end;
    int count;
} ThreadData;

void *count_words(void *arg) {
    ThreadData *data = (ThreadData *)arg;
    char buffer[BUFFER_SIZE];
    char *token;
    long pos = data->start;

    fseek(data->file, pos, SEEK_SET);
    
    if (pos != 0) {
        // Skip the partial line at the beginning
        fgets(buffer, BUFFER_SIZE, data->file);
    }

    while (ftell(data->file) < data->end && fgets(buffer, BUFFER_SIZE, data->file)) {
        token = strtok(buffer, " \n");
        while (token != NULL) {
            data->count++;
            token = strtok(NULL, " \n");
        }
    }

    pthread_exit(0);
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    FILE *file = fopen(argv[1], "r");
    if (!file) {
        perror("Error opening file");
        return 1;
    }

    fseek(file, 0, SEEK_END);
    long file_size = ftell(file);
    fseek(file, 0, SEEK_SET);

    pthread_t threads[MAX_THREADS];
    ThreadData thread_data[MAX_THREADS];

    long segment_size = file_size / MAX_THREADS;
    int total_words = 0;

    for (int i = 0; i < MAX_THREADS; i++) {
        thread_data[i].file = file;
        thread_data[i].start = i * segment_size;

        if (i == MAX_THREADS - 1) {
            thread_data[i].end = file_size; // Last segment goes to the end of the file
        } else {
            thread_data[i].end = (i + 1) * segment_size;
        }

        thread_data[i].count = 0;

        if (pthread_create(&threads[i], NULL, count_words, (void *)&thread_data[i]) != 0) {
            perror("Failed to create thread");
            return 1;
        }
    }

    for (int i = 0; i < MAX_THREADS; i++) {
        pthread_join(threads[i], NULL);
        total_words += thread_data[i].count;
    }

    printf("Total word count: %d\n", total_words);

    fclose(file);
    return 0;
}