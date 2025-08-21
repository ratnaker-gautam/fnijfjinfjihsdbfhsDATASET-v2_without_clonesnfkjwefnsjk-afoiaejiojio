//Falcon-180B DATASET v1.0 Category: Text to ASCII art generator ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <pthread.h>

#define MAX_THREADS 10
#define BUFFER_SIZE 1000000
#define DELIMITER " "

char input_buffer[BUFFER_SIZE];
int input_index = 0;

void *thread_function(void *arg) {
    char *output_buffer = (char *) malloc(BUFFER_SIZE);
    char delimiter = *(char *) arg;
    int output_index = 0;

    while (input_index < strlen(input_buffer)) {
        if (isspace(input_buffer[input_index])) {
            output_buffer[output_index++] = delimiter;
        } else {
            output_buffer[output_index++] = input_buffer[input_index++];
        }

        if (output_index >= BUFFER_SIZE - 1) {
            output_buffer[output_index] = '\0';
            printf("%s", output_buffer);
            output_index = 0;
        }
    }

    if (output_index > 0) {
        output_buffer[output_index] = '\0';
        printf("%s", output_buffer);
    }

    free(output_buffer);
    return NULL;
}

int main() {
    pthread_t threads[MAX_THREADS];
    int num_threads = 0;
    char c;

    printf("Enter text to convert to ASCII art:\n");
    while ((c = getchar())!= '\n') {
        input_buffer[input_index++] = c;
    }
    input_buffer[input_index] = '\0';

    while (num_threads < MAX_THREADS && input_index > 0) {
        pthread_create(&threads[num_threads], NULL, thread_function, &DELIMITER);
        num_threads++;
    }

    for (int i = 0; i < num_threads; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}