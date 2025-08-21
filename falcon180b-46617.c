//Falcon-180B DATASET v1.0 Category: Word Frequency Counter ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <pthread.h>

#define MAX_THREADS 10
#define BUFFER_SIZE 1000000

typedef struct {
    char word[20];
    int count;
} WordCount;

typedef struct {
    FILE *file;
    int thread_id;
} ThreadData;

void *count_words(void *data) {
    ThreadData *thread_data = data;
    FILE *file = thread_data->file;
    int thread_id = thread_data->thread_id;

    char buffer[BUFFER_SIZE];
    WordCount words[10000];
    int num_words = 0;

    while (fgets(buffer, BUFFER_SIZE, file)!= NULL) {
        char *word = strtok(buffer, ",.?!;:");
        while (word!= NULL) {
            if (num_words >= 10000) {
                printf("Thread %d: Buffer overflow! Increase the buffer size.\n", thread_id);
                break;
            }

            int i;
            for (i = 0; i < num_words; i++) {
                if (strcmp(word, words[i].word) == 0) {
                    words[i].count++;
                    break;
                }
            }

            if (i == num_words) {
                strcpy(words[num_words].word, word);
                words[num_words].count = 1;
                num_words++;
            }

            word = strtok(NULL, ",.?!;:");
        }
    }

    for (int i = 0; i < num_words; i++) {
        printf("Thread %d: %s: %d\n", thread_id, words[i].word, words[i].count);
    }

    pthread_exit(NULL);
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    FILE *file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error opening file %s\n", argv[1]);
        return 1;
    }

    pthread_t threads[MAX_THREADS];
    ThreadData thread_data[MAX_THREADS];

    int num_threads = 0;
    for (int i = 0; i < MAX_THREADS && num_threads < 10; i++) {
        thread_data[i].file = file;
        thread_data[i].thread_id = i + 1;
        pthread_create(&threads[i], NULL, count_words, &thread_data[i]);
        num_threads++;
    }

    for (int i = 0; i < num_threads; i++) {
        pthread_join(threads[i], NULL);
    }

    fclose(file);

    return 0;
}