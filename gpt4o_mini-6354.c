//GPT-4o-mini DATASET v1.0 Category: Pattern printing ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <string.h>

#define MAX_ROWS 10

// Structure to pass data to threads
typedef struct {
    int start;
    int end;
    char *pattern;
} ThreadData;

// Function to print upper half of the diamond
void *print_upper_half(void *arg) {
    ThreadData *data = (ThreadData *)arg;

    for (int i = data->start; i <= data->end; i++) {
        // Print leading spaces
        for (int j = 0; j < MAX_ROWS - i; j++) {
            printf(" ");
        }
        // Print stars
        for (int j = 0; j < (2 * i - 1); j++) {
            printf("%s", data->pattern);
        }
        printf("\n");
    }

    pthread_exit(NULL);
}

// Function to print lower half of the diamond
void *print_lower_half(void *arg) {
    ThreadData *data = (ThreadData *)arg;

    for (int i = data->start; i >= data->end; i--) {
        // Print leading spaces
        for (int j = 0; j < MAX_ROWS - i; j++) {
            printf(" ");
        }
        // Print stars
        for (int j = 0; j < (2 * i - 1); j++) {
            printf("%s", data->pattern);
        }
        printf("\n");
    }

    pthread_exit(NULL);
}

int main() {
    pthread_t threads[2];  // Thread identifiers
    ThreadData threadData[2];

    // Define pattern to print
    char pattern[10];
    strcpy(pattern, "*");

    // Initialize thread data for upper half
    threadData[0].start = 1;
    threadData[0].end = MAX_ROWS;
    threadData[0].pattern = pattern;

    // Initialize thread data for lower half
    threadData[1].start = MAX_ROWS - 1;
    threadData[1].end = 1;
    threadData[1].pattern = pattern;

    // Create threads for upper half and lower half
    if (pthread_create(&threads[0], NULL, print_upper_half, (void *)&threadData[0]) != 0) {
        perror("Failed to create thread for upper half");
        exit(EXIT_FAILURE);
    }

    if (pthread_create(&threads[1], NULL, print_lower_half, (void *)&threadData[1]) != 0) {
        perror("Failed to create thread for lower half");
        exit(EXIT_FAILURE);
    }

    // Wait for both threads to complete
    pthread_join(threads[0], NULL);
    pthread_join(threads[1], NULL);

    return 0;
}