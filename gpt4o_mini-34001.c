//GPT-4o-mini DATASET v1.0 Category: Word Frequency Counter ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <ctype.h>
#include <unistd.h>

#define MAX_WORD_LENGTH 100
#define MAX_WORDS 1000

// Structure to hold a word and its corresponding frequency
typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordFrequency;

// Shared resources
WordFrequency wordList[MAX_WORDS];
int wordCount = 0;
pthread_mutex_t mutex;

// Function to clean and normalize a word
void normalize_word(char *word) {
    int len = strlen(word);
    for (int i = 0; i < len; i++) {
        word[i] = tolower(word[i]);
    }
}

// Function to add or update a word in the word frequency list
void add_word(const char *word) {
    pthread_mutex_lock(&mutex);
    for (int i = 0; i < wordCount; i++) {
        if (strcmp(wordList[i].word, word) == 0) {
            wordList[i].count++;
            pthread_mutex_unlock(&mutex);
            return;
        }
    }
    // New word
    strcpy(wordList[wordCount].word, word);
    wordList[wordCount].count = 1;
    wordCount++;
    pthread_mutex_unlock(&mutex);
}

// Function to process a chunk of text and count word frequencies
void *process_text(void *text) {
    char *str = (char *)text;
    char *token = strtok(str, " \n\t,.!?;:");
    
    while (token != NULL) {
        normalize_word(token);
        add_word(token);
        token = strtok(NULL, " \n\t,.!?;:");
    }
    return NULL;
}

// Main function to read from a file and start word counting
int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return EXIT_FAILURE;
    }

    FILE *file = fopen(argv[1], "r");
    if (!file) {
        perror("Failed to open file");
        return EXIT_FAILURE;
    }

    char buffer[1024];
    pthread_t threads[10];
    int threadCount = 0;

    // Initialize mutex
    pthread_mutex_init(&mutex, NULL);

    // Read the file in chunks and process concurrently
    while (fgets(buffer, sizeof(buffer), file) != NULL) {
        char *textChunk = strdup(buffer);
        pthread_create(&threads[threadCount++], NULL, process_text, (void *)textChunk);
        if (threadCount >= 10) {
            for (int i = 0; i < threadCount; i++) {
                pthread_join(threads[i], NULL);
            }
            threadCount = 0;
        }
    }

    // Join remaining threads
    for (int i = 0; i < threadCount; i++) {
        pthread_join(threads[i], NULL);
    }

    fclose(file);

    // Print word frequencies
    printf("Word Frequencies:\n");
    for (int i = 0; i < wordCount; i++) {
        printf("%s: %d\n", wordList[i].word, wordList[i].count);
    }

    // Clean up
    pthread_mutex_destroy(&mutex);
    return EXIT_SUCCESS;
}