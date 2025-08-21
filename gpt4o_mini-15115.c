//GPT-4o-mini DATASET v1.0 Category: File handling ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <semaphore.h>

#define MAX_WORD_LENGTH 100
#define BUFFER_SIZE 1024
#define HASH_TABLE_SIZE 1000

typedef struct {
    char *word;
    int count;
} WordCount;

WordCount hashTable[HASH_TABLE_SIZE];
int wordCountIndex = 0;
sem_t mutex;

// Hash function for string
unsigned long hash(const char *str) {
    unsigned long hash = 5381;
    int c;
    while ((c = *str++)) {
        hash = ((hash << 5) + hash) + c; 
    }
    return hash % HASH_TABLE_SIZE;
}

// Function to add word count to the hash table
void addWord(const char *word) {
    sem_wait(&mutex);
    unsigned long index = hash(word);
    while (hashTable[index].word != NULL) {
        if (strcmp(hashTable[index].word, word) == 0) {
            hashTable[index].count++;
            sem_post(&mutex);
            return;
        }
        index = (index + 1) % HASH_TABLE_SIZE;
    }
    hashTable[index].word = strdup(word);
    hashTable[index].count = 1;
    sem_post(&mutex);
}

// Function that reads the file and counts words
void *countWords(void *filename) {
    FILE *file = fopen((char *)filename, "r");
    if (!file) {
        perror("File opening failed");
        return NULL;
    }

    char buffer[BUFFER_SIZE];
    while (fgets(buffer, sizeof(buffer), file)) {
        char *word = strtok(buffer, " \n");
        while (word != NULL) {
            addWord(word);
            word = strtok(NULL, " \n");
        }
    }

    fclose(file);
    return NULL;
}

// Function to display the word counts
void displayWordCounts() {
    printf("\nWord counts:\n");
    for (int i = 0; i < HASH_TABLE_SIZE; i++) {
        if (hashTable[i].word != NULL) {
            printf("%s: %d\n", hashTable[i].word, hashTable[i].count);
        }
    }
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return EXIT_FAILURE;
    }

    // Initialize the mutex semaphore
    sem_init(&mutex, 0, 1);

    // Initialize hash table
    for (int i = 0; i < HASH_TABLE_SIZE; i++) {
        hashTable[i].word = NULL;
        hashTable[i].count = 0;
    }

    // Create a thread to count words in the file
    pthread_t thread;
    if (pthread_create(&thread, NULL, countWords, argv[1]) != 0) {
        perror("Failed to create thread");
        return EXIT_FAILURE;
    }

    // Wait for the counting thread to finish
    pthread_join(thread, NULL);

    // Display the word counts
    displayWordCounts();

    // Cleanup
    for (int i = 0; i < HASH_TABLE_SIZE; i++) {
        if (hashTable[i].word != NULL) {
            free(hashTable[i].word);
        }
    }
    sem_destroy(&mutex);

    return EXIT_SUCCESS;
}