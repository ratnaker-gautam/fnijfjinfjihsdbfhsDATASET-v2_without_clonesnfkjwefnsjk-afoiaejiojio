//GEMINI-pro DATASET v1.0 Category: Levenshtein Distance Calculator ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <pthread.h>
#include <semaphore.h>

#define MAX_LEN 1024

typedef struct {
    char *str1;
    char *str2;
    int len1;
    int len2;
    int **matrix;
    sem_t sem;
} levenshtein_args;

void *levenshtein_thread(void *args) {
    levenshtein_args *arg = (levenshtein_args *)args;

    // Initialize the matrix
    arg->matrix = malloc(sizeof(int *) * (arg->len1 + 1));
    for (int i = 0; i <= arg->len1; i++) {
        arg->matrix[i] = malloc(sizeof(int) * (arg->len2 + 1));
    }

    // Fill in the first row and column
    for (int i = 0; i <= arg->len1; i++) {
        arg->matrix[i][0] = i;
    }
    for (int j = 0; j <= arg->len2; j++) {
        arg->matrix[0][j] = j;
    }

    // Fill in the rest of the matrix
    for (int i = 1; i <= arg->len1; i++) {
        for (int j = 1; j <= arg->len2; j++) {
            int cost = arg->str1[i - 1] == arg->str2[j - 1] ? 0 : 1;
            arg->matrix[i][j] = fmin(fmin(arg->matrix[i - 1][j] + 1, arg->matrix[i][j - 1] + 1), arg->matrix[i - 1][j - 1] + cost);
        }
    }

    // Signal the semaphore to indicate that the calculation is complete
    sem_post(&arg->sem);

    return NULL;
}

int levenshtein_distance(char *str1, char *str2) {
    int len1 = strlen(str1);
    int len2 = strlen(str2);

    // Create the argument structure
    levenshtein_args arg = {
        .str1 = str1,
        .str2 = str2,
        .len1 = len1,
        .len2 = len2,
    };

    // Initialize the semaphore
    sem_init(&arg.sem, 0, 0);

    // Create the thread
    pthread_t thread;
    pthread_create(&thread, NULL, levenshtein_thread, &arg);

    // Wait for the thread to finish
    sem_wait(&arg.sem);

    // Get the result
    int distance = arg.matrix[len1][len2];

    // Free the memory
    for (int i = 0; i <= len1; i++) {
        free(arg.matrix[i]);
    }
    free(arg.matrix);

    // Destroy the semaphore
    sem_destroy(&arg.sem);

    return distance;
}

int main() {
    char str1[] = "hello";
    char str2[] = "world";

    int distance = levenshtein_distance(str1, str2);

    printf("The Levenshtein distance between \"%s\" and \"%s\" is %d\n", str1, str2, distance);

    return 0;
}