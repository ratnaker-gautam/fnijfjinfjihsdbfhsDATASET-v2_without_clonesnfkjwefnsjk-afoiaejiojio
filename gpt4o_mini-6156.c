//GPT-4o-mini DATASET v1.0 Category: Word Frequency Counter ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 100
#define MAX_WORDS 10000
#define NUM_THREADS 4

typedef struct {
    char **words;
    int word_count;
    pthread_mutex_t *mutex;
    int *global_count;
} thread_data_t;

void *count_words(void *arg) {
    thread_data_t *data = (thread_data_t *)arg;
    int local_count[MAX_WORDS] = {0};
    char *word;
    
    // Count each word's frequency in this thread's chunk
    for (int i = 0; i < data->word_count; i++) {
        word = data->words[i];
        int found = 0;

        // Check if the word is already counted
        for (int j = 0; j < MAX_WORDS; j++) {
            if (data->global_count[j] && strcmp(word, data->words[j]) == 0) {
                found = 1;
                local_count[j]++;
                break;
            }
        }
        // If word not found, add it to global words and set count to 1
        if (!found) {
            pthread_mutex_lock(data->mutex);
            for (int k = 0; k < MAX_WORDS; k++) {
                if (data->global_count[k] == 0) {
                    data->global_count[k] = 1; // Insert word
                    local_count[k] = 1; // First occurrence
                    break;
                }
            }
            pthread_mutex_unlock(data->mutex);
        }
    }

    // Combine local counts into global count
    pthread_mutex_lock(data->mutex);
    for (int i = 0; i < MAX_WORDS; i++) {
        data->global_count[i] += local_count[i];
    }
    pthread_mutex_unlock(data->mutex);

    return NULL;
}

void to_lower_case(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower(str[i]);
    }
}

void read_file(const char *filename, char **words, int *word_count) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Unable to open file.");
        exit(EXIT_FAILURE);
    }
    char buffer[256];
    while (fscanf(file, "%255s", buffer) != EOF) {
        words[*word_count] = strdup(buffer);
        to_lower_case(words[*word_count]);
        (*word_count)++;
    }
    fclose(file);
    // Null terminate the array of words
    words[*word_count] = NULL;
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <input_file>\n", argv[0]);
        return EXIT_FAILURE;
    }

    char *words[MAX_WORDS] = {NULL};
    int word_count = 0;
    read_file(argv[1], words, &word_count);

    pthread_t threads[NUM_THREADS];
    thread_data_t thread_data[NUM_THREADS];
    pthread_mutex_t mutex;
    pthread_mutex_init(&mutex, NULL);
    int global_count[MAX_WORDS] = {0};

    for (int i = 0; i < NUM_THREADS; i++) {
        thread_data[i].words = words;
        thread_data[i].word_count = word_count / NUM_THREADS;
        thread_data[i].mutex = &mutex;
        thread_data[i].global_count = global_count;
        pthread_create(&threads[i], NULL, count_words, (void *)&thread_data[i]);
    }

    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    printf("Word Frequency:\n");
    for (int i = 0; i < MAX_WORDS; i++) {
        if (global_count[i] > 0) {
            printf("%s: %d\n", words[i], global_count[i]);
        }
    }

    for (int i = 0; i < word_count; i++) {
        free(words[i]);
    }
    pthread_mutex_destroy(&mutex);
    return EXIT_SUCCESS;
}