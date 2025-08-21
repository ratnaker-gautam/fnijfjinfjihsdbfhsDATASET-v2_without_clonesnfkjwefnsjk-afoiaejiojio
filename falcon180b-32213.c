//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>
#include <pthread.h>

#define MAX_WORD_LENGTH 100
#define MAX_NUM_THREADS 4
#define BUFFER_SIZE 100000

// Mutex to protect access to shared data
pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;

// Condition variable to signal when new data is available
pthread_cond_t condition = PTHREAD_COND_INITIALIZER;

// Buffer to store input text
char buffer[BUFFER_SIZE];

// Flag to indicate if the end of input has been reached
bool end_of_input = false;

// Number of words counted so far
int word_count = 0;

// Array of thread IDs
pthread_t threads[MAX_NUM_THREADS];

// Function to count words in a block of text
void *count_words(void *arg) {
    char *text = (char *) arg;
    char *word = strtok(text, " \t\n\r\f\v.,?!;:");
    while (word!= NULL) {
        pthread_mutex_lock(&mutex);
        if (end_of_input) {
            pthread_mutex_unlock(&mutex);
            break;
        }
        if (strlen(word) <= MAX_WORD_LENGTH) {
            word_count++;
        }
        pthread_mutex_unlock(&mutex);
        word = strtok(NULL, " \t\n\r\f\v.,?!;:");
    }
    return NULL;
}

// Function to read input from a file and distribute it among threads
void read_input(FILE *fp) {
    char ch;
    int i = 0;
    while ((ch = getc(fp))!= EOF) {
        if (i == BUFFER_SIZE - 1) {
            i = 0;
            pthread_cond_broadcast(&condition);
        }
        buffer[i++] = ch;
    }
    if (i > 0) {
        pthread_cond_broadcast(&condition);
    }
    end_of_input = true;
    for (int j = 0; j < MAX_NUM_THREADS; j++) {
        if (threads[j]!= 0) {
            pthread_join(threads[j], NULL);
        }
    }
}

// Function to create a thread
void create_thread(int id) {
    pthread_create(&threads[id], NULL, count_words, (void *) &buffer[id * BUFFER_SIZE]);
}

// Function to join all threads
void join_threads() {
    for (int i = 0; i < MAX_NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }
}

int main(int argc, char **argv) {
    FILE *fp;
    fp = fopen(argv[1], "r");
    if (fp == NULL) {
        printf("Error: Could not open file.\n");
        return 1;
    }
    read_input(fp);
    fclose(fp);
    join_threads();
    printf("Total number of words: %d\n", word_count);
    return 0;
}