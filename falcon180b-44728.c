//Falcon-180B DATASET v1.0 Category: Text Summarizer ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_SENTENCE_LENGTH 1000
#define MAX_SENTENCES 1000
#define MIN_SENTENCE_LENGTH 5

typedef struct {
    char *text;
    int length;
} Sentence;

Sentence sentences[MAX_SENTENCES];
int num_sentences = 0;

void add_sentence(char *sentence) {
    int length = strlen(sentence);

    if (length >= MIN_SENTENCE_LENGTH && length <= MAX_SENTENCE_LENGTH) {
        if (num_sentences >= MAX_SENTENCES) {
            printf("Error: Too many sentences.\n");
            return;
        }

        sentences[num_sentences].text = malloc(length + 1);
        strcpy(sentences[num_sentences].text, sentence);
        sentences[num_sentences].length = length;

        num_sentences++;
    } else {
        printf("Error: Sentence length must be between %d and %d characters.\n", MIN_SENTENCE_LENGTH, MAX_SENTENCE_LENGTH);
    }
}

void print_sentences() {
    for (int i = 0; i < num_sentences; i++) {
        printf("%s\n", sentences[i].text);
    }
}

void free_sentences() {
    for (int i = 0; i < num_sentences; i++) {
        free(sentences[i].text);
    }
}

int main() {
    char sentence[MAX_SENTENCE_LENGTH];

    printf("Enter sentences (type 'done' when finished):\n");

    while (fgets(sentence, MAX_SENTENCE_LENGTH, stdin)!= NULL) {
        if (strcmp(sentence, "done") == 0) {
            break;
        }

        add_sentence(sentence);
    }

    print_sentences();

    free_sentences();

    return 0;
}