//GPT-4o-mini DATASET v1.0 Category: Word Frequency Counter ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 100
#define HASH_SIZE 1000
#define NUM_THREADS 4

typedef struct WordNode {
    char word[MAX_WORD_LENGTH];
    int count;
    struct WordNode *next;
} WordNode;

typedef struct {
    WordNode *table[HASH_SIZE];
    pthread_mutex_t lock;
} HashMap;

HashMap wordCountMap;

unsigned int hash(const char *word) {
    unsigned int hash = 5381;
    int c;
    while ((c = *word++)) {
        hash = ((hash << 5) + hash) + c; // hash * 33 + c
    }
    return hash % HASH_SIZE;
}

void insertWord(const char *word) {
    unsigned int index = hash(word);

    pthread_mutex_lock(&wordCountMap.lock);

    WordNode *node = wordCountMap.table[index];
    while (node != NULL) {
        if (strcmp(node->word, word) == 0) {
            node->count++;
            pthread_mutex_unlock(&wordCountMap.lock);
            return;
        }
        node = node->next;
    }

    WordNode *newNode = malloc(sizeof(WordNode));
    strcpy(newNode->word, word);
    newNode->count = 1;
    newNode->next = wordCountMap.table[index];
    wordCountMap.table[index] = newNode;

    pthread_mutex_unlock(&wordCountMap.lock);
}

void *processLines(void *filePtr) {
    FILE *file = (FILE *)filePtr;
    char buffer[256];
    while (fgets(buffer, sizeof(buffer), file)) {
        char *word = strtok(buffer, " \n\t");
        while (word != NULL) {
            // Normalize the word to lowercase
            for (char *p = word; *p; ++p) {
                *p = tolower(*p);
            }
            insertWord(word);
            word = strtok(NULL, " \n\t");
        }
    }
    return NULL;
}

void printWordCounts() {
    for (int i = 0; i < HASH_SIZE; i++) {
        WordNode *node = wordCountMap.table[i];
        while (node != NULL) {
            printf("%s: %d\n", node->word, node->count);
            node = node->next;
        }
    }
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <file1> <file2> ... <fileN>\n", argv[0]);
        return EXIT_FAILURE;
    }

    wordCountMap.lock = (pthread_mutex_t)PTHREAD_MUTEX_INITIALIZER;
    memset(wordCountMap.table, 0, sizeof(wordCountMap.table));

    pthread_t threads[NUM_THREADS];
    int filesPerThread = (argc - 1) / NUM_THREADS;
    int extraFiles = (argc - 1) % NUM_THREADS;

    int threadIndex = 0;
    for (int i = 1; i < argc; i++) {
        FILE *file = fopen(argv[i], "r");
        if (!file) {
            fprintf(stderr, "Error opening file: %s\n", argv[i]);
            continue;
        }
        if (threadIndex < NUM_THREADS) {
            pthread_create(&threads[threadIndex], NULL, processLines, file);
            threadIndex++;
        } else {
            processLines(file); // Process any remaining files in main thread
        }

        if (threadIndex >= NUM_THREADS) {
            for (int j = 0; j < NUM_THREADS; j++) {
                pthread_join(threads[j], NULL);
            }
            threadIndex = 0; // Reset for the next batch of files
        }
        fclose(file);
    }
    
    // Wait for any remaining threads
    while (threadIndex > 0) {
        pthread_join(threads[--threadIndex], NULL);
    }

    printWordCounts();

    // Cleanup
    for (int i = 0; i < HASH_SIZE; i++) {
        WordNode *node = wordCountMap.table[i];
        while (node != NULL) {
            WordNode *temp = node;
            node = node->next;
            free(temp);
        }
    }

    pthread_mutex_destroy(&wordCountMap.lock);
    
    return EXIT_SUCCESS;
}