//GPT-4o-mini DATASET v1.0 Category: Palindrome Checker ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>

#define MAX_LENGTH 256
#define NUM_THREADS 4

typedef struct {
    char *string;
    int start;
    int end;
    int *result; // Pointer to the result variable
} PalindromeData;

void *check_palindrome(void *arg) {
    PalindromeData *data = (PalindromeData *)arg;
    int s = data->start;
    int e = data->end;
    
    while (s < e) {
        if (data->string[s] != data->string[e]) {
            *(data->result) = 0; // Not a palindrome
            return NULL;
        }
        s++;
        e--;
    }

    return NULL; // This thread found it to be a palindrome
}

int is_palindrome(char *string) {
    int length = strlen(string);
    if (length == 0) return 1; // Empty string is a palindrome

    int result = 1; // Assume it's a palindrome by default
    pthread_t threads[NUM_THREADS];
    PalindromeData thread_data[NUM_THREADS];

    int segment_length = length / NUM_THREADS;
    for (int i = 0; i < NUM_THREADS; i++) {
        int start = i * segment_length;
        int end = (i == NUM_THREADS - 1) ? (length - 1) : (start + segment_length - 1);

        // Create thread data for passing to each thread
        thread_data[i].string = string;
        thread_data[i].start = start;
        thread_data[i].end = end;
        thread_data[i].result = &result;

        // Create a new thread to check this segment
        if (pthread_create(&threads[i], NULL, check_palindrome, &thread_data[i]) != 0) {
            fprintf(stderr, "Error creating thread\n");
            return -1;
        }
    }

    // Wait for all threads to finish
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    return result; // Will be 1 for palindrome, 0 for not
}

int main() {
    char input[MAX_LENGTH];

    printf("Enter a string to check if it's a palindrome: ");
    if (fgets(input, sizeof(input), stdin) != NULL) {
        // Remove newline character if present
        input[strcspn(input, "\n")] = 0;

        // Check for palindrome
        int result = is_palindrome(input);

        if (result) {
            printf("\"%s\" is a palindrome!\n", input);
        } else {
            printf("\"%s\" is not a palindrome.\n", input);
        }
    } else {
        fprintf(stderr, "Error reading input.\n");
    }

    return 0;
}