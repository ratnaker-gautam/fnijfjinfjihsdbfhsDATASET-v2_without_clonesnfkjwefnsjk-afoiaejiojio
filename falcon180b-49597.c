//Falcon-180B DATASET v1.0 Category: Typing Speed Test ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <pthread.h>

#define NUM_THREADS 10
#define NUM_WORDS 1000
#define WORD_LENGTH 5

struct word_t {
    char word[WORD_LENGTH];
    int index;
};

void *thread_func(void *arg) {
    struct word_t *word = (struct word_t *) arg;
    char input[WORD_LENGTH];

    printf("Thread %d: Type the word '%s'\n", word->index, word->word);
    fflush(stdout);
    scanf("%s", input);

    // Check if user input matches the given word
    if (strcmp(input, word->word) == 0) {
        printf("Thread %d: Correct!\n", word->index);
    } else {
        printf("Thread %d: Incorrect. The correct word was '%s'.\n", word->index, word->word);
    }

    pthread_exit(0);
}

int main() {
    struct word_t words[NUM_WORDS];
    pthread_t threads[NUM_THREADS];
    int i, j;

    // Generate random words
    srand(time(NULL));
    for (i = 0; i < NUM_WORDS; i++) {
        for (j = 0; j < WORD_LENGTH; j++) {
            words[i].word[j] = rand() % 26 + 'a';
        }
        words[i].word[WORD_LENGTH - 1] = '\0';
        words[i].index = i;
    }

    // Create threads
    for (i = 0; i < NUM_THREADS; i++) {
        pthread_create(&threads[i], NULL, thread_func, &words[i]);
    }

    // Join threads
    for (i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}