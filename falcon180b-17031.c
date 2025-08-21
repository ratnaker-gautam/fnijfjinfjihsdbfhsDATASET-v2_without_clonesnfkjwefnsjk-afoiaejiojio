//Falcon-180B DATASET v1.0 Category: User Input Sanitizer ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <ctype.h>

#define MAX_INPUT_SIZE 100
#define MAX_THREADS 10

typedef struct {
    char input[MAX_INPUT_SIZE];
    char sanitized_input[MAX_INPUT_SIZE];
    int sanitized_input_len;
    int thread_id;
} thread_data_t;

void *sanitize_input(void *arg) {
    thread_data_t *data = (thread_data_t *)arg;
    int i, j;
    char *ptr;

    // Remove leading/trailing whitespace
    for (i = 0, j = 0; i < strlen(data->input); i++) {
        if (!isspace(data->input[i])) {
            data->sanitized_input[j++] = data->input[i];
        }
    }
    data->sanitized_input[j] = '\0';
    data->sanitized_input_len = j;

    // Replace non-alphanumeric characters with underscores
    for (i = 0, j = 0; i < strlen(data->sanitized_input); i++) {
        if (isalnum(data->sanitized_input[i])) {
            data->sanitized_input[j++] = data->sanitized_input[i];
        } else {
            data->sanitized_input[j++] = '_';
        }
    }
    data->sanitized_input[j] = '\0';

    pthread_exit(0);
}

int main() {
    int i, num_threads, max_threads = MAX_THREADS;
    pthread_t threads[MAX_THREADS];
    thread_data_t thread_data[MAX_THREADS];
    char *input;
    int input_len;

    srand(time(NULL));
    num_threads = rand() % max_threads + 1;

    for (i = 0; i < num_threads; i++) {
        thread_data[i].thread_id = i;
        pthread_create(&threads[i], NULL, sanitize_input, &thread_data[i]);
    }

    for (i = 0; i < num_threads; i++) {
        pthread_join(threads[i], NULL);
    }

    printf("Sanitized input: ");
    for (i = 0; i < num_threads; i++) {
        printf("%s", thread_data[i].sanitized_input);
    }
    printf("\n");

    return 0;
}