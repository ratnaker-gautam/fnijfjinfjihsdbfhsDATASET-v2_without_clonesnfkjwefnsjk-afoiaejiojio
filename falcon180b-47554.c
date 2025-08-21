//Falcon-180B DATASET v1.0 Category: Cat Language Translator ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <pthread.h>

#define MAX_SENTENCE_LENGTH 1000
#define NUM_THREADS 4

typedef struct {
    char sentence[MAX_SENTENCE_LENGTH];
    int sentence_length;
    pthread_t thread_id;
} Sentence;

void *translate_sentence(void *sentence_ptr) {
    Sentence *sentence = (Sentence *) sentence_ptr;
    char translated_sentence[MAX_SENTENCE_LENGTH];
    strcpy(translated_sentence, sentence->sentence);
    for (int i = 0; i < sentence->sentence_length; i++) {
        if (translated_sentence[i] == 'a') {
            translated_sentence[i] = 'b';
        } else if (translated_sentence[i] == 'b') {
            translated_sentence[i] = 'a';
        }
    }
    printf("Thread %lu translated sentence: %s\n", sentence->thread_id, translated_sentence);
    pthread_exit(0);
}

int main() {
    char input_sentence[MAX_SENTENCE_LENGTH];
    printf("Enter a sentence: ");
    fgets(input_sentence, MAX_SENTENCE_LENGTH, stdin);
    input_sentence[strcspn(input_sentence, "\n")] = '\0'; // Remove newline character
    int sentence_length = strlen(input_sentence);

    if (sentence_length > MAX_SENTENCE_LENGTH) {
        printf("Sentence is too long.\n");
        return 1;
    }

    pthread_t threads[NUM_THREADS];
    Sentence sentences[NUM_THREADS];

    for (int i = 0; i < NUM_THREADS; i++) {
        int chunk_size = sentence_length / NUM_THREADS;
        if (i == NUM_THREADS - 1) {
            chunk_size = sentence_length % NUM_THREADS;
        }
        strncpy(sentences[i].sentence, input_sentence, chunk_size);
        sentences[i].sentence_length = chunk_size;
        sentences[i].thread_id = i;
        pthread_create(&threads[i], NULL, translate_sentence, &sentences[i]);
    }

    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}