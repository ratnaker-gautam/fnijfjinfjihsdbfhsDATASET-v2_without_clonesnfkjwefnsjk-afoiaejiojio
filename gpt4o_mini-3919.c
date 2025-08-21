//GPT-4o-mini DATASET v1.0 Category: Text to ASCII art generator ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <string.h>
#include <unistd.h>

#define MAX_TEXT_LENGTH 255
#define MAX_THREADS 5
#define ASCII_WIDTH 5

typedef struct {
    char *input;
    int start_index;
    int length;
} ThreadData;

void *text_to_ascii(void *arg) {
    ThreadData *data = (ThreadData *)arg;
    char *input = data->input;
    int start = data->start_index;
    int length = data->length;

    for (int i = start; i < start + length; ++i) {
        if (input[i] >= 32 && input[i] <= 126) { // Check if character is printable
            printf("Character: '%c' ASCII Code: %d\n", input[i], input[i]);
        }
    }
    
    pthread_exit(NULL);
}

int main() {
    char input_text[MAX_TEXT_LENGTH];
    printf("Enter a string (max %d characters): ", MAX_TEXT_LENGTH);
    fgets(input_text, sizeof(input_text), stdin);
    input_text[strcspn(input_text, "\n")] = 0; // Remove newline

    int length = strlen(input_text);
    if (length == 0) {
        printf("No input provided. Exiting.\n");
        return 1;
    }

    pthread_t threads[MAX_THREADS];
    ThreadData thread_data[MAX_THREADS];
    int chunk_size = length / MAX_THREADS + (length % MAX_THREADS != 0); // Determine chunk size

    for (int i = 0; i < MAX_THREADS; ++i) {
        if (i * chunk_size < length) {
            thread_data[i].input = input_text;
            thread_data[i].start_index = i * chunk_size;
            thread_data[i].length = (i + 1) * chunk_size < length ? chunk_size : length - i * chunk_size;

            if (pthread_create(&threads[i], NULL, text_to_ascii, (void *)&thread_data[i]) != 0) {
                perror("Failed to create thread");
                return 1;
            }
        } else {
            break; // Stop creating threads if no more characters
        }
    }

    // Join threads to ensure all complete before exiting
    for (int i = 0; i < MAX_THREADS; ++i) {
        if (threads[i]) {
            pthread_join(threads[i], NULL);
        }
    }

    printf("ASCII conversion completed.\n");
    return 0;
}