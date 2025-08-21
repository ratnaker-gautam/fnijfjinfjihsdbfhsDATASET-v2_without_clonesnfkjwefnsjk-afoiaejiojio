//GPT-4o-mini DATASET v1.0 Category: Pattern printing ; Style: asynchronous
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define MAX_ROWS 10

void* print_pattern(void* arg);
void* print_spaces(void* arg);

typedef struct {
    int row;
    int max_rows;
} PatternArgs;

int main() {
    pthread_t threads[MAX_ROWS * 2];
    PatternArgs args[MAX_ROWS];

    // Create threads to print the pattern
    for (int i = 0; i < MAX_ROWS; i++) {
        args[i].row = i + 1;
        args[i].max_rows = MAX_ROWS;

        // Thread to print spaces
        if (pthread_create(&threads[i], NULL, print_spaces, &args[i]) != 0) {
            perror("Failed to create thread");
            return 1;
        }

        // Thread to print stars
        if (pthread_create(&threads[MAX_ROWS + i], NULL, print_pattern, &args[i]) != 0) {
            perror("Failed to create thread");
            return 1;
        }
    }

    // Wait for all threads to finish
    for (int i = 0; i < MAX_ROWS * 2; i++) {
        pthread_join(threads[i], NULL);
    }

    printf("\nPyramid pattern printed asynchronously!\n");
    return 0;
}

// Function to print spaces before stars in a row
void* print_spaces(void* arg) {
    PatternArgs* args = (PatternArgs*) arg;
    for (int j = 0; j < args->max_rows - args->row; j++) {
        printf(" ");
        fflush(stdout);
        usleep(1000); // Sleep to simulate delay
    }
    return NULL;
}

// Function to print stars in a pyramid form
void* print_pattern(void* arg) {
    PatternArgs* args = (PatternArgs*) arg;
    for (int j = 0; j < args->row; j++) {
        printf("*");
        fflush(stdout);
        usleep(1000); // Sleep to simulate delay
    }
    printf("\n");
    return NULL;
}