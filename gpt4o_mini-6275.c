//GPT-4o-mini DATASET v1.0 Category: Compression algorithms ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>

#define MAX_THREADS 4
#define BUFFER_SIZE 1024

typedef struct {
    char *input;
    char *output;
    int start;
    int end;
} ThreadData;

void *compress(void *arg) {
    ThreadData *data = (ThreadData *)arg;
    int count = 0;
    int outputIndex = 0;

    for (int i = data->start; i < data->end; i++) {
        count++;
        if (i + 1 >= data->end || data->input[i] != data->input[i + 1]) {
            outputIndex += sprintf(data->output + outputIndex, "%c%d", data->input[i], count);
            count = 0;
        }
    }
    
    return NULL;
}

void createThreads(char *input, char *output, int length) {
    pthread_t threads[MAX_THREADS];
    ThreadData threadData[MAX_THREADS];
    int segmentSize = length / MAX_THREADS;

    for (int i = 0; i < MAX_THREADS; i++) {
        threadData[i].input = input;
        threadData[i].output = output + (i * BUFFER_SIZE / MAX_THREADS); // Point output to a buffer section
        threadData[i].start = i * segmentSize;
        threadData[i].end = (i == MAX_THREADS - 1) ? length : (i + 1) * segmentSize;
        
        pthread_create(&threads[i], NULL, compress, (void *)&threadData[i]);
    }

    for (int i = 0; i < MAX_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }
}

int main() {
    char input[BUFFER_SIZE];
    char output[BUFFER_SIZE] = {0};

    // Read input string
    printf("Enter a string to compress: ");
    fgets(input, BUFFER_SIZE, stdin);
    input[strcspn(input, "\n")] = 0; // Remove trailing newline

    int length = strlen(input);
    if (length == 0) {
        printf("Input cannot be empty.\n");
        return 1;
    }

    createThreads(input, output, length);

    // Normalize output by removing possible empty sections
    printf("Compressed Output: %s\n", output);

    return 0;
}