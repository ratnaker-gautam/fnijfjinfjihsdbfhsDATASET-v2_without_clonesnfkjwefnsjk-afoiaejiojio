//GEMINI-pro DATASET v1.0 Category: Word Frequency Counter ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>

#define MAX_THREADS 8

typedef struct {
    char *word;
    int count;
} word_count_t;

typedef struct {
    char *filename;
    int num_threads;
    word_count_t *word_counts;
} thread_args_t;

void *count_words(void *args) {
    thread_args_t *thread_args = (thread_args_t *)args;
    FILE *fp = fopen(thread_args->filename, "r");
    if (fp == NULL) {
        perror("fopen");
        pthread_exit(NULL);
    }

    char *line = NULL;
    size_t len = 0;
    while (getline(&line, &len, fp) != -1) {
        char *word = strtok(line, " ");
        while (word != NULL) {
            int found = 0;
            for (int i = 0; i < thread_args->num_threads; i++) {
                if (strcmp(word, thread_args->word_counts[i].word) == 0) {
                    thread_args->word_counts[i].count++;
                    found = 1;
                    break;
                }
            }
            if (!found) {
                thread_args->word_counts[thread_args->num_threads].word = strdup(word);
                thread_args->word_counts[thread_args->num_threads].count = 1;
                thread_args->num_threads++;
            }
            word = strtok(NULL, " ");
        }
    }

    fclose(fp);

    pthread_exit(NULL);
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    char *filename = argv[1];

    pthread_t threads[MAX_THREADS];
    thread_args_t thread_args[MAX_THREADS];

    word_count_t word_counts[MAX_THREADS];

    int num_threads = 0;

    for (int i = 0; i < MAX_THREADS; i++) {
        thread_args[i].filename = filename;
        thread_args[i].num_threads = &num_threads;
        thread_args[i].word_counts = word_counts;

        pthread_create(&threads[i], NULL, count_words, &thread_args[i]);
    }

    for (int i = 0; i < MAX_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    // Print the word counts
    for (int i = 0; i < num_threads; i++) {
        printf("%s: %d\n", word_counts[i].word, word_counts[i].count);
        free(word_counts[i].word);
    }

    return 0;
}