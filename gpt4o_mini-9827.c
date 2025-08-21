//GPT-4o-mini DATASET v1.0 Category: String manipulation ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <time.h>

#define STRING_LENGTH 100
#define NUM_THREADS 4

char originalString[STRING_LENGTH + 1];
char modifiedChunks[NUM_THREADS][STRING_LENGTH / NUM_THREADS + 1];
pthread_mutex_t mutex;

void *modify_string(void *arg) {
    int thread_id = *(int *)arg;
    int chunk_size = (STRING_LENGTH + NUM_THREADS - 1) / NUM_THREADS; // To handle uneven distribution
    int start = thread_id * chunk_size;
    int end = start + chunk_size < STRING_LENGTH ? start + chunk_size : STRING_LENGTH;

    for (int i = start; i < end; i++) {
        // In this example, we will convert characters to uppercase
        if (originalString[i] >= 'a' && originalString[i] <= 'z') {
            modifiedChunks[thread_id][i - start] = originalString[i] - 32; // Convert to uppercase
        } else {
            modifiedChunks[thread_id][i - start] = originalString[i];
        }
    }
    modifiedChunks[thread_id][end - start] = '\0'; // Null-terminate the string chunk
    pthread_exit(NULL);
}

void create_random_string() {
    srand(time(NULL));
    for (int i = 0; i < STRING_LENGTH; i++) {
        originalString[i] = 'a' + rand() % 26; // Random lowercase letters
    }
    originalString[STRING_LENGTH] = '\0'; // Null-terminate the original string
}

void combine_modified_chunks(char *finalString) {
    finalString[0] = '\0'; 
    for (int i = 0; i < NUM_THREADS; i++) {
        strcat(finalString, modifiedChunks[i]);
    }
}

int main() {
    pthread_t threads[NUM_THREADS];
    int thread_ids[NUM_THREADS];
    char finalString[STRING_LENGTH + 1];

    create_random_string();
    printf("Original String: %s\n", originalString);

    for (int i = 0; i < NUM_THREADS; i++) {
        thread_ids[i] = i;
        pthread_create(&threads[i], NULL, modify_string, (void *)&thread_ids[i]);
    }

    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    combine_modified_chunks(finalString);

    printf("Modified String: %s\n", finalString);

    return 0;
}