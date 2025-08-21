//GPT-4o-mini DATASET v1.0 Category: String manipulation ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <ctype.h>

#define MAX_STRING_LENGTH 1024
#define NUM_THREADS 3

typedef struct {
    char *input;
    char *result;
} ThreadData;

void *reverse_string(void *data) {
    ThreadData *threadData = (ThreadData *)data;
    size_t len = strlen(threadData->input);
    for (size_t i = 0; i < len; i++) {
        threadData->result[len - 1 - i] = threadData->input[i];
    }
    threadData->result[len] = '\0';
    return NULL;
}

void *change_case(void *data) {
    ThreadData *threadData = (ThreadData *)data;
    size_t len = strlen(threadData->input);
    for (size_t i = 0; i < len; i++) {
        if (islower(threadData->input[i])) {
            threadData->result[i] = toupper(threadData->input[i]);
        } else {
            threadData->result[i] = tolower(threadData->input[i]);
        }
    }
    threadData->result[len] = '\0';
    return NULL;
}

void *count_vowels(void *data) {
    ThreadData *threadData = (ThreadData *)data;
    size_t count = 0;
    for (size_t i = 0; threadData->input[i] != '\0'; i++) {
        char c = tolower(threadData->input[i]);
        if (c == 'a' || c == 'e' || c == 'i' || c == 'o' || c == 'u') {
            count++;
        }
    }
    sprintf(threadData->result, "%zu", count);
    return NULL;
}

int main() {
    char input[MAX_STRING_LENGTH];
    printf("Enter a string (max length %d): ", MAX_STRING_LENGTH - 1);
    fgets(input, MAX_STRING_LENGTH, stdin);
    input[strcspn(input, "\n")] = '\0'; // Remove newline character

    pthread_t threads[NUM_THREADS];
    ThreadData threadData[NUM_THREADS];
    char reversed[MAX_STRING_LENGTH]; 
    char case_changed[MAX_STRING_LENGTH];
    char vowel_count[10];

    threadData[0].input = input;
    threadData[0].result = reversed;

    threadData[1].input = input;
    threadData[1].result = case_changed;

    threadData[2].input = input;
    threadData[2].result = vowel_count;

    // Create threads for string manipulation
    pthread_create(&threads[0], NULL, reverse_string, (void *)&threadData[0]);
    pthread_create(&threads[1], NULL, change_case, (void *)&threadData[1]);
    pthread_create(&threads[2], NULL, count_vowels, (void *)&threadData[2]);

    // Wait for all threads to finish
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    // Output the results
    printf("Original string: %s\n", input);
    printf("Reversed string: %s\n", reversed);
    printf("Case changed string: %s\n", case_changed);
    printf("Number of vowels: %s\n", vowel_count);

    return 0;
}