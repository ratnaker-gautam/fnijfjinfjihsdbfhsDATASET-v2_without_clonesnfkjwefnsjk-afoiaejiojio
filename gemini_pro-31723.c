//GEMINI-pro DATASET v1.0 Category: Levenshtein Distance Calculator ; Style: asynchronous
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <pthread.h>
#include <stdbool.h>

typedef struct {
    char *str1;
    char *str2;
    size_t len1;
    size_t len2;
    size_t **matrix;
} levenshtein_args;

void *levenshtein_worker(void *args) {
    levenshtein_args *arg = (levenshtein_args *)args;

    size_t i, j;
    // Initialize the first row and column
    for (i = 0; i <= arg->len1; i++) {
        arg->matrix[i][0] = i;
    }
    for (j = 0; j <= arg->len2; j++) {
        arg->matrix[0][j] = j;
    }

    // Calculate the Levenshtein distance
    for (i = 1; i <= arg->len1; i++) {
        for (j = 1; j <= arg->len2; j++) {
            size_t cost = arg->str1[i - 1] == arg->str2[j - 1] ? 0 : 1;
            arg->matrix[i][j] = fmin(
                fmin(arg->matrix[i - 1][j] + 1, arg->matrix[i][j - 1] + 1),
                arg->matrix[i - 1][j - 1] + cost
            );
        }
    }

    return NULL;
}

size_t levenshtein_distance(char *str1, char *str2) {
    pthread_t tid;
    levenshtein_args arg;
    arg.str1 = str1;
    arg.str2 = str2;
    arg.len1 = strlen(str1);
    arg.len2 = strlen(str2);
    arg.matrix = (size_t **)malloc(sizeof(size_t *) * (arg.len1 + 1));
    for (size_t i = 0; i <= arg.len1; i++) {
        arg.matrix[i] = (size_t *)malloc(sizeof(size_t) * (arg.len2 + 1));
    }

    pthread_create(&tid, NULL, levenshtein_worker, &arg);
    pthread_join(tid, NULL);

    size_t result = arg.matrix[arg.len1][arg.len2];

    // Free the allocated memory
    for (size_t i = 0; i <= arg.len1; i++) {
        free(arg.matrix[i]);
    }
    free(arg.matrix);

    return result;
}

int main() {
    char *str1 = "Hello";
    char *str2 = "World";

    size_t distance = levenshtein_distance(str1, str2);

    printf("The Levenshtein distance between '%s' and '%s' is %lu\n", str1, str2, distance);

    return 0;
}