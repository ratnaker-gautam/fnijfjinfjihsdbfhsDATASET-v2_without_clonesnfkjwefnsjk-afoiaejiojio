//GPT-4o-mini DATASET v1.0 Category: Word Frequency Counter ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <ctype.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/stat.h>

#define MAX_WORD_LENGTH 100
#define MAX_WORDS 10000
#define BUFFER_SIZE 1024

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

WordCount wordCounts[MAX_WORDS];
int totalWords = 0;
pthread_mutex_t mutex;

void toLowerCase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower(str[i]);
    }
}

void* processWords(void *arg) {
    char *buffer = (char *)arg;
    char *token = strtok(buffer, " \n");
    
    while (token != NULL) {
        toLowerCase(token);
        pthread_mutex_lock(&mutex);
        int found = 0;
        
        for (int i = 0; i < totalWords; i++) {
            if (strcmp(wordCounts[i].word, token) == 0) {
                wordCounts[i].count++;
                found = 1;
                break;
            }
        }
        if (!found && totalWords < MAX_WORDS) {
            strcpy(wordCounts[totalWords].word, token);
            wordCounts[totalWords].count = 1;
            totalWords++;
        }
        pthread_mutex_unlock(&mutex);
        token = strtok(NULL, " \n");
    }
    return NULL;
}

void* readFromFile(void *filename) {
    char buffer[BUFFER_SIZE];
    FILE *file = fopen((char *)filename, "r");
    
    if (!file) {
        perror("Error opening file");
        return NULL;
    }
    
    while (fgets(buffer, BUFFER_SIZE, file)) {
        pthread_t thread;
        char *data = strdup(buffer); // Allocate memory for the copy of the buffer
        pthread_create(&thread, NULL, processWords, data);
        pthread_detach(thread); // Detach thread to allow it to run independently
    }
    
    fclose(file);
    return NULL;
}

void printWordCounts() {
    for (int i = 0; i < totalWords; i++) {
        printf("%s: %d\n", wordCounts[i].word, wordCounts[i].count);
    }
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return EXIT_FAILURE;
    }
    
    pthread_mutex_init(&mutex, NULL);
    
    pthread_t readerThread;
    pthread_create(&readerThread, NULL, readFromFile, argv[1]);
    
    pthread_join(readerThread, NULL);
    
    sleep(1); // Sleep to give all threads time to finish processing
    pthread_mutex_lock(&mutex);
    printWordCounts();
    pthread_mutex_unlock(&mutex);
    
    pthread_mutex_destroy(&mutex);
    return EXIT_SUCCESS;
}