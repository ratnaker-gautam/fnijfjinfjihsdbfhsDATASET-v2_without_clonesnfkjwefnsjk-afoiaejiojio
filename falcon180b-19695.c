//Falcon-180B DATASET v1.0 Category: Palindrome Checker ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>
#include <pthread.h>

#define MAX_THREADS 10
#define MAX_WORD_LENGTH 100

bool is_palindrome(char *word);
void *check_palindromes(void *arg);

int main() {
    char input_buffer[MAX_WORD_LENGTH];
    int num_threads = 1;
    pthread_t threads[MAX_THREADS];

    // Prompt user for input
    printf("Enter a list of words to check for palindromes (separated by spaces):\n");
    fgets(input_buffer, MAX_WORD_LENGTH, stdin);

    // Parse input into words
    char *word = strtok(input_buffer, " ");
    while (word!= NULL) {
        // Create new thread to check palindrome
        pthread_create(&threads[num_threads - 1], NULL, check_palindromes, word);

        // Increment number of threads
        num_threads++;

        // Get next word
        word = strtok(NULL, " ");
    }

    // Wait for all threads to finish
    for (int i = 0; i < num_threads; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}

bool is_palindrome(char *word) {
    int length = strlen(word);
    for (int i = 0; i < length / 2; i++) {
        if (tolower(word[i])!= tolower(word[length - i - 1])) {
            return false;
        }
    }
    return true;
}

void *check_palindromes(void *arg) {
    char *word = arg;
    if (is_palindrome(word)) {
        printf("%s is a palindrome\n", word);
    } else {
        printf("%s is not a palindrome\n", word);
    }
    return NULL;
}