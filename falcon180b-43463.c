//Falcon-180B DATASET v1.0 Category: Palindrome Checker ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define MAX_THREADS 10

// Mutex for critical section
pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;

// Condition variable for threads to wait on
pthread_cond_t cond = PTHREAD_COND_INITIALIZER;

// Array to store thread IDs
pthread_t threads[MAX_THREADS];

// Function to check if a string is a palindrome
int is_palindrome(char *str) {
    int len = strlen(str);
    for (int i = 0; i < len / 2; i++) {
        if (str[i]!= str[len - i - 1]) {
            return 0;
        }
    }
    return 1;
}

// Function executed by each thread
void *check_palindrome(void *arg) {
    char *str = (char *) arg;
    int result = is_palindrome(str);

    // Lock mutex before signaling condition variable
    pthread_mutex_lock(&mutex);

    // Signal main thread that a palindrome has been found
    if (result) {
        printf("%s is a palindrome.\n", str);
    } else {
        printf("%s is not a palindrome.\n", str);
    }

    // Unlock mutex
    pthread_mutex_unlock(&mutex);

    // Notify main thread that a thread has finished
    pthread_cond_signal(&cond);

    return NULL;
}

// Main function
int main() {
    char *strings[] = {"racecar", "hello", "world", "A man a plan a canal Panama"};
    int num_strings = sizeof(strings) / sizeof(strings[0]);

    // Create threads
    for (int i = 0; i < num_strings; i++) {
        pthread_create(&threads[i], NULL, check_palindrome, (void *) strings[i]);
    }

    // Wait for threads to finish
    for (int i = 0; i < num_strings; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}