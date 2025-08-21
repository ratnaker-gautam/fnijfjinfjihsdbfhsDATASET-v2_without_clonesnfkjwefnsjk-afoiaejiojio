//LLAMA2-13B DATASET v1.0 Category: Word Count Tool ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <semaphore.h>

#define BUFFER_SIZE 1024
#define THREAD_COUNT 4

// Structure to store the words and their counts
typedef struct {
    char *word;
    int count;
} word_count;

// Array to store the words and their counts
word_count *words;

// Semaphore to synchronize the access to the words array
sem_t sem;

// Function to init the word count tool
void init_tool(void) {
    words = calloc(BUFFER_SIZE, sizeof(word_count));
    sem_init(&sem, 0, BUFFER_SIZE);
}

// Function to add a word to the word count tool
void add_word(char *word) {
    word_count *new_word = calloc(1, sizeof(word_count));
    new_word->word = word;
    new_word->count = 1;

    // Add the new word to the end of the words array
    sem_wait(&sem);
    words = realloc(words, (words->count + 1) * sizeof(word_count));
    words[words->count] = *new_word;
    sem_post(&sem);
}

// Function to get the word count for a given word
int get_count(char *word) {
    int count = 0;

    // Wait for the semaphore to ensure that the words array is not modified
    sem_wait(&sem);

    // Iterate through the words array and count the occurrences of the given word
    for (int i = 0; i < words->count; i++) {
        if (strcmp(words[i].word, word) == 0) {
            count++;
        }
    }

    // Release the semaphore
    sem_post(&sem);

    return count;
}

// Function to print the word count for each word
void print_counts(void) {
    for (int i = 0; i < words->count; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }
}

int main(void) {
    init_tool();

    // Start 4 threads to add words to the word count tool
    pthread_t threads[THREAD_COUNT];
    for (int i = 0; i < THREAD_COUNT; i++) {
        pthread_create(&threads[i], NULL, add_word, NULL);
    }

    // Wait for all threads to finish
    for (int i = 0; i < THREAD_COUNT; i++) {
        pthread_join(threads[i], NULL);
    }

    // Print the word counts
    print_counts();

    return 0;
}