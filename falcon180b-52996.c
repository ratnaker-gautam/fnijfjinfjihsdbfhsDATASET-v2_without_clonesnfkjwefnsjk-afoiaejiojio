//Falcon-180B DATASET v1.0 Category: Palindrome Checker ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define MAX_THREADS 10
#define MAX_STRING_SIZE 1000

char *strings[MAX_THREADS];
int string_sizes[MAX_THREADS];
int num_threads;

void *palindrome_checker(void *arg) {
    int i, j;
    char *string = (char *) arg;
    int size = string_sizes[num_threads - 1];

    for (i = 0, j = size - 1; i < j; i++, j--) {
        if (string[i]!= string[j]) {
            return NULL;
        }
    }

    printf("String '%s' is a palindrome.\n", string);
    return NULL;
}

int main() {
    int i;
    char input_string[MAX_STRING_SIZE];

    printf("Enter up to %d strings, each no longer than %d characters:\n", MAX_THREADS, MAX_STRING_SIZE - 1);

    for (i = 0; i < MAX_THREADS; i++) {
        fgets(input_string, MAX_STRING_SIZE, stdin);
        input_string[strcspn(input_string, "\n")] = '\0';
        strings[i] = input_string;
        string_sizes[i] = strlen(input_string);
    }

    num_threads = i;

    pthread_t threads[num_threads];

    for (i = 0; i < num_threads; i++) {
        pthread_create(&threads[i], NULL, palindrome_checker, (void *) strings[i]);
    }

    for (i = 0; i < num_threads; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}