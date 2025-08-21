//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>

#define NUM_THREADS 4

// Mutex for critical section
pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;

// Word count
int word_count = 0;

// Array to store words
char words[100][100];

// Function to count words in a line
void count_words(char* line) {
    char* word = strtok(line, " ");
    while (word!= NULL) {
        strcpy(words[word_count], word);
        word_count++;
        word = strtok(NULL, " ");
    }
}

// Function to display word count
void display_word_count() {
    int i;
    for (i = 0; i < word_count; i++) {
        printf("%s ", words[i]);
    }
    printf("\nTotal words: %d\n", word_count);
}

// Function executed by each thread
void* count_words_thread(void* arg) {
    FILE* fp = (FILE*) arg;
    char line[100];
    while (fgets(line, sizeof(line), fp)!= NULL) {
        pthread_mutex_lock(&mutex);
        count_words(line);
        pthread_mutex_unlock(&mutex);
    }
    return NULL;
}

int main(int argc, char** argv) {
    if (argc!= 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    FILE* fp = fopen(argv[1], "r");
    if (fp == NULL) {
        printf("Error opening file\n");
        return 1;
    }

    int i;
    for (i = 0; i < NUM_THREADS; i++) {
        pthread_t thread_id;
        pthread_create(&thread_id, NULL, count_words_thread, fp);
    }

    // Join all threads
    for (i = 0; i < NUM_THREADS; i++) {
        pthread_join(NULL, NULL);
    }

    // Display word count
    display_word_count();

    return 0;
}