//Falcon-180B DATASET v1.0 Category: Text Summarizer ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>
#include <pthread.h>

#define MAX_SENTENCE_LENGTH 1000
#define MAX_SENTENCES 1000
#define MAX_THREADS 4

typedef struct {
    char *sentence;
    int length;
} Sentence;

Sentence sentences[MAX_SENTENCES];
int num_sentences = 0;

void *process_sentence(void *arg) {
    int i = *(int *) arg;
    Sentence *sentence = &sentences[i];

    char *word = strtok(sentence->sentence, " ");
    while (word!= NULL) {
        printf("%s ", word);
        word = strtok(NULL, " ");
    }
    printf("\n");

    pthread_exit(NULL);
}

int main() {
    FILE *file = fopen("input.txt", "r");
    if (file == NULL) {
        fprintf(stderr, "Error opening input file.\n");
        exit(1);
    }

    char line[MAX_SENTENCE_LENGTH];
    while (fgets(line, MAX_SENTENCE_LENGTH, file)!= NULL) {
        int length = strlen(line);
        if (length > MAX_SENTENCE_LENGTH - 1) {
            fprintf(stderr, "Sentence too long: %s\n", line);
            continue;
        }

        Sentence *new_sentence = &sentences[num_sentences];
        new_sentence->sentence = strdup(line);
        new_sentence->length = length;
        num_sentences++;
    }

    fclose(file);

    pthread_t threads[MAX_THREADS];
    for (int i = 0; i < num_sentences; i++) {
        pthread_create(&threads[i % MAX_THREADS], NULL, process_sentence, &i);
    }

    for (int i = 0; i < num_sentences; i++) {
        pthread_join(threads[i % MAX_THREADS], NULL);
    }

    return 0;
}