//Falcon-180B DATASET v1.0 Category: Levenshtein Distance Calculator ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>

#define MAX_SIZE 1000
#define MAX_THREADS 4

typedef struct {
    int start;
    int end;
    int **matrix;
} ThreadData;

void *calculate_distance(void *arg) {
    ThreadData *data = (ThreadData *) arg;
    int i, j, k, len1, len2, cost;

    for (i = data->start; i <= data->end; i++) {
        for (j = 0; j <= data->end; j++) {
            if (i == 0 || j == 0) {
                data->matrix[i][j] = i + j;
            } else if (data->matrix[i - 1][j] == data->matrix[i][j - 1]) {
                data->matrix[i][j] = data->matrix[i - 1][j - 1] + 1;
            } else {
                cost = 1;
                if (data->matrix[i - 1][j] > data->matrix[i][j - 1]) {
                    cost = data->matrix[i - 1][j];
                } else {
                    cost = data->matrix[i][j - 1];
                }
                data->matrix[i][j] = cost + 1;
            }
        }
    }

    return NULL;
}

int main() {
    int num_threads, i, len1, len2;
    char *str1, *str2;
    pthread_t threads[MAX_THREADS];
    ThreadData data[MAX_THREADS];

    printf("Enter string 1: ");
    scanf("%s", str1);
    len1 = strlen(str1);

    printf("Enter string 2: ");
    scanf("%s", str2);
    len2 = strlen(str2);

    num_threads = (len1 + len2) / MAX_SIZE;

    for (i = 0; i < num_threads; i++) {
        data[i].start = i * MAX_SIZE;
        data[i].end = (i == num_threads - 1)? len1 + len2 : (i + 1) * MAX_SIZE;
        data[i].matrix = (int **) malloc(len1 + 1 * sizeof(int *));
        for (int j = 0; j <= len1; j++) {
            data[i].matrix[j] = (int *) malloc((len2 + 1) * sizeof(int));
            memset(data[i].matrix[j], 0, (len2 + 1) * sizeof(int));
        }
    }

    for (i = 0; i < num_threads; i++) {
        pthread_create(&threads[i], NULL, calculate_distance, (void *) &data[i]);
    }

    for (i = 0; i < num_threads; i++) {
        pthread_join(threads[i], NULL);
    }

    int distance = data[num_threads - 1].matrix[len1][len2];

    printf("Levenshtein distance: %d\n", distance);

    return 0;
}