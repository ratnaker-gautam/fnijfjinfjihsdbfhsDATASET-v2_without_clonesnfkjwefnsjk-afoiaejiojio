//Falcon-180B DATASET v1.0 Category: Palindrome Checker ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <ctype.h>

#define BUFFER_SIZE 1000
#define MAX_THREADS 10

typedef struct {
    char *input;
    int start_index;
    int end_index;
} thread_data_t;

void *palindrome_checker(void *data) {
    thread_data_t *thread_data = (thread_data_t *) data;
    char *input = thread_data->input;
    int start_index = thread_data->start_index;
    int end_index = thread_data->end_index;

    int i = start_index;
    int j = end_index;

    while (i < j) {
        if (tolower(input[i])!= tolower(input[j])) {
            pthread_exit(NULL);
        }
        i++;
        j--;
    }

    pthread_exit(NULL);
}

int main() {
    char input[BUFFER_SIZE];

    printf("Enter a string to check for palindrome: ");
    fgets(input, BUFFER_SIZE, stdin);

    int length = strlen(input);

    if (length == 0) {
        printf("Empty string\n");
        return 0;
    }

    int num_threads = length / 2;

    if (num_threads == 0) {
        num_threads = 1;
    }

    if (num_threads > MAX_THREADS) {
        num_threads = MAX_THREADS;
    }

    pthread_t threads[num_threads];

    for (int i = 0; i < num_threads; i++) {
        thread_data_t *thread_data = malloc(sizeof(thread_data_t));
        thread_data->input = input;
        thread_data->start_index = i * (length / num_threads);
        thread_data->end_index = (i + 1) * (length / num_threads) - 1;

        pthread_create(&threads[i], NULL, palindrome_checker, thread_data);
    }

    for (int i = 0; i < num_threads; i++) {
        pthread_join(threads[i], NULL);
    }

    if (length % 2 == 0) {
        printf("Palindrome\n");
    } else {
        printf("Not a palindrome\n");
    }

    return 0;
}