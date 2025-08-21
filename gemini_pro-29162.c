//GEMINI-pro DATASET v1.0 Category: Levenshtein Distance Calculator ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <string.h>

#define MAX_WORD_LEN 100
#define MAX_THREADS 4

typedef struct {
    char *str1;
    char *str2;
    int len1;
    int len2;
    int **matrix;
} levenshtein_args;

void *levenshtein_worker(void *arg) {
    levenshtein_args *args = (levenshtein_args *)arg;

    for (int i = args->len1 - 1; i >= 0; i--) {
        for (int j = args->len2 - 1; j >= 0; j--) {
            if (args->str1[i] == args->str2[j]) {
                args->matrix[i][j] = args->matrix[i+1][j+1];
            } else {
                int min = args->matrix[i+1][j];
                if (args->matrix[i][j+1] < min) {
                    min = args->matrix[i][j+1];
                }
                if (args->matrix[i+1][j+1] < min) {
                    min = args->matrix[i+1][j+1];
                }
                args->matrix[i][j] = min + 1;
            }
        }
    }

    pthread_exit(NULL);
}

int levenshtein_distance(char *str1, char *str2) {
    int len1 = strlen(str1);
    int len2 = strlen(str2);

    if (len1 == 0) {
        return len2;
    } else if (len2 == 0) {
        return len1;
    }

    int **matrix = (int **)malloc(sizeof(int *) * len1);
    for (int i = 0; i < len1; i++) {
        matrix[i] = (int *)malloc(sizeof(int) * len2);
    }

    levenshtein_args args;
    args.str1 = str1;
    args.str2 = str2;
    args.len1 = len1;
    args.len2 = len2;
    args.matrix = matrix;

    int num_threads = MAX_THREADS;
    if (num_threads > len1) {
        num_threads = len1;
    }

    pthread_t threads[num_threads];
    for (int i = 0; i < num_threads; i++) {
        pthread_create(&threads[i], NULL, levenshtein_worker, &args);
    }

    for (int i = 0; i < num_threads; i++) {
        pthread_join(threads[i], NULL);
    }

    int distance = matrix[0][0];

    for (int i = 0; i < len1; i++) {
        free(matrix[i]);
    }
    free(matrix);

    return distance;
}

int main() {
    char *str1 = "hello";
    char *str2 = "world";

    int distance = levenshtein_distance(str1, str2);

    printf("The Levenshtein distance between \"%s\" and \"%s\" is %d\n", str1, str2, distance);

    return 0;
}