//GPT-4o-mini DATASET v1.0 Category: Word Frequency Counter ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_WORD_LENGTH 100
#define NUM_THREADS 4
#define MAX_WORDS 1000

typedef struct {
    char *file_name;
    int thread_id;
    int total_threads;
    int word_count;
} ThreadData;

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

WordCount word_freq[MAX_WORDS];
int total_words = 0;
pthread_mutex_t lock;

void to_lowercase(char *word) {
    for (int i = 0; word[i]; i++) {
        word[i] = tolower(word[i]);
    }
}

void *count_words(void *arg) {
    ThreadData *t_data = (ThreadData *)arg;
    FILE *file = fopen(t_data->file_name, "r");
    if (file == NULL) {
        perror("Error opening file");
        pthread_exit(NULL);
    }

    char word[MAX_WORD_LENGTH];
    int i;

    while (fscanf(file, " %99s", word) == 1) {
        to_lowercase(word);
        pthread_mutex_lock(&lock);
        bool found = false;

        for (i = 0; i < total_words; i++) {
            if (strcmp(word_freq[i].word, word) == 0) {
                word_freq[i].count++;
                found = true;
                break;
            }
        }

        if (!found && total_words < MAX_WORDS) {
            strcpy(word_freq[total_words].word, word);
            word_freq[total_words].count = 1;
            total_words++;
        }

        pthread_mutex_unlock(&lock);
    }
    
    fclose(file);
    pthread_exit(NULL);
}

void print_word_frequencies() {
    for (int i = 0; i < total_words; i++) {
        printf("%s: %d\n", word_freq[i].word, word_freq[i].count);
    }
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <file_name>\n", argv[0]);
        return 1;
    }

    pthread_t threads[NUM_THREADS];
    ThreadData thread_data[NUM_THREADS];
    pthread_mutex_init(&lock, NULL);

    for (int i = 0; i < NUM_THREADS; i++) {
        thread_data[i].file_name = argv[1];
        thread_data[i].thread_id = i;
        thread_data[i].total_threads = NUM_THREADS;

        pthread_create(&threads[i], NULL, count_words, (void *)&thread_data[i]);
    }

    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    pthread_mutex_destroy(&lock);
    print_word_frequencies();

    return 0;
}