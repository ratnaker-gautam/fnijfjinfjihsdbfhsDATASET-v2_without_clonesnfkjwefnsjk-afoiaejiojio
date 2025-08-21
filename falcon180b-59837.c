//Falcon-180B DATASET v1.0 Category: Text Summarizer ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <pthread.h>
#include <semaphore.h>

#define MAX_SENTENCE_LENGTH 1000
#define MAX_SENTENCES 1000
#define NUM_THREADS 4

typedef struct {
    char sentence[MAX_SENTENCE_LENGTH];
    int length;
} Sentence;

void *process_sentence(void *arg) {
    Sentence *sentence = (Sentence *) arg;
    char *token = strtok(sentence->sentence, " ");
    while (token!= NULL) {
        printf("%s\n", token);
        token = strtok(NULL, " ");
    }
    return NULL;
}

int main() {
    FILE *input_file;
    char input_buffer[MAX_SENTENCE_LENGTH];
    Sentence sentences[MAX_SENTENCES];
    pthread_t threads[NUM_THREADS];
    int num_sentences = 0;

    input_file = fopen("input.txt", "r");
    if (input_file == NULL) {
        printf("Error opening input file.\n");
        exit(1);
    }

    while (fgets(input_buffer, MAX_SENTENCE_LENGTH, input_file)!= NULL) {
        if (num_sentences >= MAX_SENTENCES) {
            printf("Maximum number of sentences reached.\n");
            break;
        }
        sentences[num_sentences].length = strlen(input_buffer);
        strcpy(sentences[num_sentences].sentence, input_buffer);
        num_sentences++;
    }

    fclose(input_file);

    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_create(&threads[i], NULL, process_sentence, &sentences[i * (MAX_SENTENCES / NUM_THREADS)]);
    }

    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}