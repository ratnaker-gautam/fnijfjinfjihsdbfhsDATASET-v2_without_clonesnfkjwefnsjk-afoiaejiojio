//GPT-4o-mini DATASET v1.0 Category: Word Frequency Counter ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>

#define MAX_WORD_LENGTH 100
#define MAX_WORDS 10000
#define NUM_THREADS 4
#define CHUNK_SIZE 1024

typedef struct {
    char **words;
    int count;
} WordFrequency;

pthread_mutex_t lock;
WordFrequency global_freq;

void *count_words(void *arg) {
    char *data = (char *) arg;
    WordFrequency local_freq = { .words = malloc(MAX_WORDS * sizeof(char *)), .count = 0 };

    char *token = strtok(data, " \n\r\t.,;:!?");
    while (token != NULL) {
        // Check for duplicate words in local_freq
        int found = 0;
        for (int i = 0; i < local_freq.count; i++) {
            if (strcmp(local_freq.words[i], token) == 0) {
                found = 1;
                break;
            }
        }
        if (!found) {
            local_freq.words[local_freq.count] = malloc(MAX_WORD_LENGTH);
            strcpy(local_freq.words[local_freq.count], token);
            local_freq.count++;
        }
        token = strtok(NULL, " \n\r\t.,;:!?");
    }

    pthread_mutex_lock(&lock);
    // Merge local frequency into global frequency
    for (int i = 0; i < local_freq.count; i++) {
        int found = 0;
        for (int j = 0; j < global_freq.count; j++) {
            if (strcmp(global_freq.words[j], local_freq.words[i]) == 0) {
                found = 1;
                break;
            }
        }
        if (!found && global_freq.count < MAX_WORDS) {
            global_freq.words[global_freq.count] = malloc(MAX_WORD_LENGTH);
            strcpy(global_freq.words[global_freq.count], local_freq.words[i]);
            global_freq.count++;
        }
    }
    pthread_mutex_unlock(&lock);

    for (int i = 0; i < local_freq.count; i++) {
        free(local_freq.words[i]);
    }
    free(local_freq.words);
    return NULL;
}

void print_word_frequencies() {
    printf("Word Frequencies:\n");
    for (int i = 0; i < global_freq.count; i++) {
        printf("%s\n", global_freq.words[i]);
        free(global_freq.words[i]);
    }
}

int main() {
    pthread_t threads[NUM_THREADS];
    char *chunks[NUM_THREADS];
    global_freq.words = malloc(MAX_WORDS * sizeof(char *));
    global_freq.count = 0;

    // Sample text input
    const char *text = "This is a sample text for the word frequency counter. "
                       "This text contains several words, and we will count "
                       "the frequency of each word in this text.";

    // Simulate splitting into chunks (for demo purposes)
    for (int i = 0; i < NUM_THREADS; i++) {
        chunks[i] = malloc(CHUNK_SIZE);
        strncpy(chunks[i], text + i * (strlen(text) / NUM_THREADS), CHUNK_SIZE);
    }

    pthread_mutex_init(&lock, NULL);

    // Creating threads to process each chunk
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_create(&threads[i], NULL, count_words, (void *)chunks[i]);
    }

    // Wait for all threads to finish
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
        free(chunks[i]);
    }

    // Print global word frequencies
    print_word_frequencies();

    pthread_mutex_destroy(&lock);
    free(global_freq.words);
    return 0;
}