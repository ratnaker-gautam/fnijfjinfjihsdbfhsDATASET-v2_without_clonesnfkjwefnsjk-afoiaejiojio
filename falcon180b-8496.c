//Falcon-180B DATASET v1.0 Category: Typing Speed Test ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <pthread.h>

#define MAX_WORDS 1000
#define MAX_THREADS 10

// Struct for passing data to threads
typedef struct {
    char word[20];
    int index;
} WordData;

// Function for each thread to execute
void *thread_func(void *param) {
    WordData *data = (WordData *)param;
    printf("Thread %d: %s\n", data->index, data->word);
    return NULL;
}

int main() {
    // Array of words to type
    char words[MAX_WORDS][20] = {"apple", "banana", "cherry", "date", "elderberry", "fig", "grape", "honeydew", "kiwi", "lemon", "mango", "nectarine", "orange", "pear", "quince", "raspberry", "strawberry", "tangerine", "watermelon"};
    int num_words = sizeof(words)/sizeof(words[0]);

    // Initialize random seed
    srand(time(NULL));

    // Create threads
    pthread_t threads[MAX_THREADS];
    for (int i = 0; i < num_words; i++) {
        int index = rand() % MAX_THREADS;
        while (index == -1) {
            index = rand() % MAX_THREADS;
        }
        WordData data;
        strcpy(data.word, words[i]);
        data.index = index;
        pthread_create(&threads[index], NULL, thread_func, &data);
        index = -1;
    }

    // Join threads
    for (int i = 0; i < MAX_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}