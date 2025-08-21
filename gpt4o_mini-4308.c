//GPT-4o-mini DATASET v1.0 Category: Compression algorithms ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>

#define MAX_THREADS 4

typedef struct {
    char *input;
    int start;
    int end;
    char *output;
    int outputSize;
} ThreadData;

void* rleCompress(void* arg) {
    ThreadData* data = (ThreadData*) arg;
    char* input = data->input;
    int start = data->start;
    int end = data->end;
    char* output = data->output;
    
    int count = 1;
    int outputIndex = 0;

    for (int i = start; i < end; i++) {
        if (i + 1 < end && input[i] == input[i + 1]) {
            count++;
        } else {
            outputIndex += sprintf(output + outputIndex, "%d%c", count, input[i]);
            count = 1;
        }
    }
    output[outputIndex] = '\0'; // null terminate output string
    data->outputSize = outputIndex;
    
    return NULL;
}

char* compressString(char* input) {
    int len = strlen(input);
    char* output = malloc(len * 2); // Allocate maximum possible size for RLE
    pthread_t threads[MAX_THREADS];
    ThreadData threadData[MAX_THREADS];
    
    int segmentSize = len / MAX_THREADS;
    
    for (int i = 0; i < MAX_THREADS; i++) {
        threadData[i].input = input;
        threadData[i].start = i * segmentSize;
        // Last thread takes the remaining part
        threadData[i].end = (i == MAX_THREADS - 1) ? len : (i + 1) * segmentSize;
        threadData[i].output = output + (i * len); // staggered output
        threadData[i].outputSize = 0;
        
        pthread_create(&threads[i], NULL, rleCompress, &threadData[i]);
    }

    for (int i = 0; i < MAX_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    // Merge the results
    char* finalOutput = malloc(len * 2); // Allocate for final output
    int finalIndex = 0;

    for (int i = 0; i < MAX_THREADS; i++) {
        strncat(finalOutput, threadData[i].output, threadData[i].outputSize);
    }

    free(output); // Free unneeded intermediate output
    return finalOutput;
}

int main() {
    char* testString = "aaabbbcccaaaeeefffffgggggiiiii";
    printf("Original String: %s\n", testString);
    
    char* compressedString = compressString(testString);
    printf("Compressed String: %s\n", compressedString);
    
    free(compressedString);
    return 0;
}