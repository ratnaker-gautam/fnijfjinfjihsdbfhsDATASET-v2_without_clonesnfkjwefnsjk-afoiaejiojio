//GEMINI-pro DATASET v1.0 Category: String manipulation ; Style: multi-threaded
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_THREADS 4
#define MAX_STR_LEN 100

typedef struct {
    char *str;
    int len;
    int start;
    int end;
} thread_args_t;

void *thread_func(void *args) {
    thread_args_t *arg = (thread_args_t *)args;

    // Calculate the length of the substring to be reversed
    int sub_len = arg->end - arg->start;

    // Allocate memory for the reversed substring
    char *reversed_sub = malloc(sub_len + 1);
    if (reversed_sub == NULL) {
        perror("malloc");
        exit(EXIT_FAILURE);
    }

    // Reverse the substring
    int i;
    for (i = 0; i < sub_len; i++) {
        reversed_sub[i] = arg->str[arg->end - i - 1];
    }
    reversed_sub[sub_len] = '\0';

    // Replace the original substring with the reversed substring
    memcpy(arg->str + arg->start, reversed_sub, sub_len);

    // Free the allocated memory
    free(reversed_sub);

    return NULL;
}

int main() {
    // Get the input string
    char str[MAX_STR_LEN];
    printf("Enter a string: ");
    fgets(str, MAX_STR_LEN, stdin);

    // Calculate the length of the string
    int len = strlen(str);

    // Create a thread pool
    pthread_t threads[MAX_THREADS];

    // Create the thread arguments
    thread_args_t args[MAX_THREADS];

    // Divide the string into substrings and assign them to threads
    int num_threads = MAX_THREADS;
    int sub_len = len / num_threads;
    int start = 0;
    int end = sub_len;
    int i;
    for (i = 0; i < num_threads; i++) {
        args[i].str = str;
        args[i].len = len;
        args[i].start = start;
        args[i].end = end;
        start = end;
        end += sub_len;
    }

    // Create the threads
    for (i = 0; i < num_threads; i++) {
        if (pthread_create(&threads[i], NULL, thread_func, &args[i]) != 0) {
            perror("pthread_create");
            exit(EXIT_FAILURE);
        }
    }

    // Wait for the threads to finish
    for (i = 0; i < num_threads; i++) {
        if (pthread_join(threads[i], NULL) != 0) {
            perror("pthread_join");
            exit(EXIT_FAILURE);
        }
    }

    // Print the reversed string
    printf("Reversed string: %s\n", str);

    return 0;
}