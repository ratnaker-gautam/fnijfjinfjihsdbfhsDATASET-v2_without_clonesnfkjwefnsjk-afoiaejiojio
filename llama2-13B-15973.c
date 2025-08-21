//LLAMA2-13B DATASET v1.0 Category: Word Count Tool ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <semaphore.h>

#define MAX_WORD_COUNT 10000
#define MAX_WORDS 100

struct word {
    char *word;
    int count;
};

typedef struct word Word;

sem_t sem;

void *thread_fn(void *arg) {
    Word *words = arg;
    int i = 0;

    while (i < MAX_WORD_COUNT) {
        Word *word = words + i;
        int count = word->count;

        if (count > 0) {
            printf("%d. %s (%d times)\n", i + 1, word->word, count);
            sem_post(&sem);
        }

        i++;
    }

    return NULL;
}

int main() {
    sem_init(&sem, 0, MAX_WORD_COUNT);

    char *words[MAX_WORDS];
    int i = 0;

    // Populate words array
    words[i] = "the";
    words[i + 1] = "quick";
    words[i + 2] = "brown";
    words[i + 3] = "fox";

    // Create threads
    pthread_t threads[MAX_WORDS];
    for (int j = 0; j < MAX_WORDS; j++) {
        pthread_create(&threads[j], NULL, thread_fn, words + j);
    }

    // Wait for all threads to finish
    for (int j = 0; j < MAX_WORDS; j++) {
        pthread_join(threads[j], NULL);
    }

    sem_destroy(&sem);

    return 0;
}