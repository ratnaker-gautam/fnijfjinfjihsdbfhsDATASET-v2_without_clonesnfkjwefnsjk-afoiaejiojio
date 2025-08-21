//GPT-4o-mini DATASET v1.0 Category: String manipulation ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <ctype.h>

#define STRING_LENGTH 1024
#define NUM_THREADS 4

char str[STRING_LENGTH];
pthread_mutex_t mutex;

void *convert_to_upper(void *arg) {
    int thread_id = *((int *)arg);
    int portion_size = strlen(str) / NUM_THREADS;
    int start_index = thread_id * portion_size;
    int end_index = (thread_id == NUM_THREADS - 1) ? strlen(str) : start_index + portion_size;

    for (int i = start_index; i < end_index; i++) {
        pthread_mutex_lock(&mutex); // Locking the mutex
        str[i] = toupper(str[i]);
        pthread_mutex_unlock(&mutex); // Unlocking the mutex
    }
    return NULL;
}

void *reverse_segment(void *arg) {
    int thread_id = *((int *)arg);
    int portion_size = strlen(str) / NUM_THREADS;
    int start_index = thread_id * portion_size;
    int end_index = (thread_id == NUM_THREADS - 1) ? strlen(str) : start_index + portion_size;

    // Reverse the segment
    int left = start_index;
    int right = end_index - 1;

    while (left < right) {
        pthread_mutex_lock(&mutex); // Locking the mutex
        char temp = str[left];
        str[left] = str[right];
        str[right] = temp;
        pthread_mutex_unlock(&mutex); // Unlocking the mutex
        left++;
        right--;
    }
    return NULL;
}

void *replace_spaces(void *arg) {
    int thread_id = *((int *)arg);
    int portion_size = strlen(str) / NUM_THREADS;
    int start_index = thread_id * portion_size;
    int end_index = (thread_id == NUM_THREADS - 1) ? strlen(str) : start_index + portion_size;

    for (int i = start_index; i < end_index; i++) {
        pthread_mutex_lock(&mutex); // Locking the mutex
        if (str[i] == ' ') {
            str[i] = '_'; // Replace space with underscore
        }
        pthread_mutex_unlock(&mutex); // Unlocking the mutex
    }
    return NULL;
}

int main() {
    pthread_t threads[NUM_THREADS];
    int thread_ids[NUM_THREADS];
    pthread_mutex_init(&mutex, NULL);

    // Initialize a string
    printf("Enter a string (max 1024 characters): ");
    fgets(str, STRING_LENGTH, stdin);
    str[strcspn(str, "\n")] = 0; // Remove new line character from string

    // Create threads for converting to upper case
    for (int i = 0; i < NUM_THREADS; i++) {
        thread_ids[i] = i;
        pthread_create(&threads[i], NULL, convert_to_upper, (void *)&thread_ids[i]);
    }

    // Wait for all threads to finish
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    printf("String after converting to uppercase: %s\n", str);

    // Reset threads for reversing segments
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_create(&threads[i], NULL, reverse_segment, (void *)&thread_ids[i]);
    }

    // Wait for all threads to finish
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    printf("String after reversing segments: %s\n", str);

    // Reset threads for replacing spaces
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_create(&threads[i], NULL, replace_spaces, (void *)&thread_ids[i]);
    }

    // Wait for all threads to finish
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    printf("Final string after replacing spaces: %s\n", str);

    pthread_mutex_destroy(&mutex);
    return 0;
}