//Falcon-180B DATASET v1.0 Category: Text Summarizer ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <pthread.h>

#define MAX_SENTENCE_LENGTH 100
#define MAX_SENTENCES 1000
#define NUM_THREADS 4

typedef struct {
    char sentence[MAX_SENTENCE_LENGTH];
    int length;
} sentence_t;

typedef struct {
    sentence_t *sentences;
    int num_sentences;
} text_t;

void *count_words(void *arg) {
    text_t *text = (text_t *) arg;
    int i;

    for (i = 0; i < text->num_sentences; i++) {
        char *word = strtok(text->sentences[i].sentence, " ");
        while (word!= NULL) {
            printf("%s ", word);
            word = strtok(NULL, " ");
        }
        printf("\n");
    }

    return NULL;
}

int main() {
    FILE *fp;
    char buffer[MAX_SENTENCE_LENGTH];
    text_t text;

    fp = fopen("input.txt", "r");
    if (fp == NULL) {
        printf("Error opening input file.\n");
        exit(1);
    }

    text.sentences = (sentence_t *) malloc(MAX_SENTENCES * sizeof(sentence_t));
    text.num_sentences = 0;

    pthread_t threads[NUM_THREADS];
    int rc;
    int i;

    for (i = 0; i < NUM_THREADS; i++) {
        rc = pthread_create(&threads[i], NULL, count_words, (void *) &text);
        if (rc) {
            printf("Error creating thread %d.\n", i);
            exit(1);
        }
    }

    while (fgets(buffer, MAX_SENTENCE_LENGTH, fp)!= NULL) {
        if (text.num_sentences >= MAX_SENTENCES) {
            printf("Maximum number of sentences reached.\n");
            break;
        }

        int length = strlen(buffer);
        if (length > MAX_SENTENCE_LENGTH) {
            printf("Sentence too long.\n");
            continue;
        }

        strcpy(text.sentences[text.num_sentences].sentence, buffer);
        text.sentences[text.num_sentences].length = length;
        text.num_sentences++;
    }

    fclose(fp);

    for (i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}