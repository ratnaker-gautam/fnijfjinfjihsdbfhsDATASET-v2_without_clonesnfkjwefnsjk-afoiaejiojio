//GPT-4o-mini DATASET v1.0 Category: String manipulation ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <string.h>
#include <ctype.h>

#define MAX_STRING_LENGTH 256
#define NUM_THREADS 3

// Shared data structure
typedef struct {
    char input[MAX_STRING_LENGTH];
    char reversed[MAX_STRING_LENGTH];
    char upper[MAX_STRING_LENGTH];
    int vowel_count;
} SharedData;

SharedData sharedData;

// Reversing the string
void* reverse_string(void* arg) {
    int len = strlen(sharedData.input);
    for (int i = 0; i < len; i++) {
        sharedData.reversed[i] = sharedData.input[len - 1 - i];
    }
    sharedData.reversed[len] = '\0'; // Null-terminate the reversed string
    return NULL;
}

// Converting the string to uppercase
void* to_uppercase(void* arg) {
    int len = strlen(sharedData.input);
    for (int i = 0; i < len; i++) {
        sharedData.upper[i] = toupper(sharedData.input[i]);
    }
    sharedData.upper[len] = '\0'; // Null-terminate the uppercase string
    return NULL;
}

// Counting vowels in the string
void* count_vowels(void* arg) {
    int count = 0;
    int len = strlen(sharedData.input);
    for (int i = 0; i < len; i++) {
        char c = tolower(sharedData.input[i]);
        if (c == 'a' || c == 'e' || c == 'i' || c == 'o' || c == 'u') {
            count++;
        }
    }
    sharedData.vowel_count = count; // Store the count
    return NULL;
}

int main() {
    pthread_t threads[NUM_THREADS];

    // Input from user
    printf("Enter a string (max 255 characters): ");
    fgets(sharedData.input, MAX_STRING_LENGTH, stdin);
    sharedData.input[strcspn(sharedData.input, "\n")] = 0; // Remove newline character

    // Create threads for each operation
    pthread_create(&threads[0], NULL, reverse_string, NULL);
    pthread_create(&threads[1], NULL, to_uppercase, NULL);
    pthread_create(&threads[2], NULL, count_vowels, NULL);

    // Wait for all threads to complete
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    // Display results
    printf("Original String: %s\n", sharedData.input);
    printf("Reversed String: %s\n", sharedData.reversed);
    printf("Uppercase String: %s\n", sharedData.upper);
    printf("Number of Vowels: %d\n", sharedData.vowel_count);

    return 0;
}