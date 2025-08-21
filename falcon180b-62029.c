//Falcon-180B DATASET v1.0 Category: Performance-Critical Component ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NUM_THREADS 16
#define MAX_NUM_ITERATIONS 10000000
#define MAX_NUM_STRINGS 1000000
#define MAX_STRING_LENGTH 100

typedef struct {
    char *string;
    int length;
} StringData;

void *count_vowels(void *arg) {
    StringData *data = (StringData *) arg;
    int count = 0;
    for (int i = 0; i < data->length; i++) {
        if (data->string[i] == 'a' || data->string[i] == 'e' || data->string[i] == 'i' || data->string[i] == 'o' || data->string[i] == 'u') {
            count++;
        }
    }
    return (void *) count;
}

int main(int argc, char *argv[]) {
    if (argc < 3) {
        printf("Usage: %s <num_threads> <num_iterations>\n", argv[0]);
        return 1;
    }

    int num_threads = atoi(argv[1]);
    int num_iterations = atoi(argv[2]);

    if (num_threads <= 0 || num_threads > MAX_NUM_THREADS) {
        printf("Invalid number of threads.\n");
        return 1;
    }

    if (num_iterations <= 0) {
        printf("Invalid number of iterations.\n");
        return 1;
    }

    pthread_t threads[MAX_NUM_THREADS];
    StringData data[MAX_NUM_ITERATIONS];

    for (int i = 0; i < num_iterations; i++) {
        data[i].string = malloc(MAX_STRING_LENGTH * sizeof(char));
        data[i].length = rand() % MAX_STRING_LENGTH + 1;
        for (int j = 0; j < data[i].length; j++) {
            data[i].string[j] = rand() % 26 + 'a';
        }
    }

    for (int i = 0; i < num_threads; i++) {
        pthread_create(&threads[i], NULL, count_vowels, &data[i * num_iterations / num_threads]);
    }

    for (int i = 0; i < num_threads; i++) {
        pthread_join(threads[i], NULL);
    }

    for (int i = 0; i < num_iterations; i++) {
        free(data[i].string);
    }

    return 0;
}