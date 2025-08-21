//Falcon-180B DATASET v1.0 Category: Text Summarizer ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <pthread.h>

#define MAX_SENTENCE_LENGTH 100
#define NUM_SENTENCES 1000
#define NUM_THREADS 4

typedef struct {
    int id;
    char sentence[MAX_SENTENCE_LENGTH];
} Sentence;

void *summarize_sentences(void *arg) {
    int i, j, k;
    char summary[MAX_SENTENCE_LENGTH];
    Sentence *sentences = (Sentence *) arg;

    for (i = 0; i < NUM_SENTENCES; i++) {
        if (strcmp(sentences[i].sentence, "")!= 0) {
            summary[k++] = sentences[i].sentence[0];
        }
    }

    summary[k] = '\0';
    printf("Summary: %s\n", summary);

    return NULL;
}

int main() {
    int i, j;
    char input_buffer[MAX_SENTENCE_LENGTH];
    Sentence sentences[NUM_SENTENCES];

    for (i = 0; i < NUM_SENTENCES; i++) {
        strcpy(sentences[i].sentence, "");
    }

    pthread_t threads[NUM_THREADS];

    for (i = 0; i < NUM_THREADS; i++) {
        pthread_create(&threads[i], NULL, summarize_sentences, (void *) &sentences);
    }

    while (fgets(input_buffer, MAX_SENTENCE_LENGTH, stdin)!= NULL) {
        for (j = 0; j < strlen(input_buffer); j++) {
            if (isalpha(input_buffer[j])) {
                strncat(sentences[i % NUM_SENTENCES].sentence, &input_buffer[j], 1);
            }
        }

        i++;
    }

    for (i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}