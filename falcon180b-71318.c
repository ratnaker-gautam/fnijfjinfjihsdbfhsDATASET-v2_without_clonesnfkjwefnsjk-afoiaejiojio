//Falcon-180B DATASET v1.0 Category: User Input Sanitizer ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>

#define MAX_THREADS 10
#define MAX_INPUT_LENGTH 100

typedef struct {
    char input[MAX_INPUT_LENGTH];
    int input_length;
} input_t;

void * sanitize_input(void *arg) {
    input_t *input = (input_t *) arg;

    // Sanitize input
    for (int i = 0; i < input->input_length; i++) {
        if (input->input[i] == '\n') {
            input->input[i] = '\0';
        }
    }

    // Print sanitized input
    printf("Sanitized input: %s\n", input->input);

    return NULL;
}

int main() {
    pthread_t threads[MAX_THREADS];
    input_t inputs[MAX_THREADS];

    int num_threads = 0;

    // Read inputs from user and store in input_t structs
    while (num_threads < MAX_THREADS && fgets(inputs[num_threads].input, MAX_INPUT_LENGTH, stdin)!= NULL) {
        inputs[num_threads].input_length = strlen(inputs[num_threads].input);
        num_threads++;
    }

    // Create threads to sanitize inputs
    for (int i = 0; i < num_threads; i++) {
        pthread_create(&threads[i], NULL, sanitize_input, &inputs[i]);
    }

    // Join threads
    for (int i = 0; i < num_threads; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}