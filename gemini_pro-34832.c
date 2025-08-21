//GEMINI-pro DATASET v1.0 Category: Levenshtein Distance Calculator ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <semaphore.h>

typedef struct {
    int distance;
    char *str1;
    char *str2;
} result_t;

void *levenshtein_distance(void *arg) {
    result_t *result = (result_t *)arg;

    int len1 = strlen(result->str1);
    int len2 = strlen(result->str2);

    int matrix[len1 + 1][len2 + 1];

    for (int i = 0; i <= len1; i++) {
        matrix[i][0] = i;
    }
    for (int j = 0; j <= len2; j++) {
        matrix[0][j] = j;
    }

    for (int i = 1; i <= len1; i++) {
        for (int j = 1; j <= len2; j++) {
            int cost = (result->str1[i - 1] == result->str2[j - 1]) ? 0 : 1;
            int min1 = matrix[i - 1][j] + 1;
            int min2 = matrix[i][j - 1] + 1;
            int min3 = matrix[i - 1][j - 1] + cost;
            matrix[i][j] = fmin(fmin(min1, min2), min3);
        }
    }

    result->distance = matrix[len1][len2];
    return NULL;
}

int main() {
    char *str1 = "kitten";
    char *str2 = "sitting";

    result_t result;
    result.str1 = str1;
    result.str2 = str2;

    pthread_t thread;
    sem_t semaphore;
    sem_init(&semaphore, 0, 0);

    pthread_create(&thread, NULL, levenshtein_distance, &result);

    sem_wait(&semaphore);

    printf("The Levenshtein distance between \"%s\" and \"%s\" is %d\n", str1, str2, result.distance);

    pthread_join(thread, NULL);
    sem_destroy(&semaphore);

    return 0;
}