//Falcon-180B DATASET v1.0 Category: Text Summarizer ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SENTENCE_LENGTH 1000
#define MAX_SENTENCES 1000

typedef struct {
    char *text;
    int length;
} Sentence;

Sentence sentences[MAX_SENTENCES];
int num_sentences = 0;

void add_sentence(char *text) {
    if (num_sentences >= MAX_SENTENCES) {
        printf("Error: Too many sentences.\n");
        return;
    }

    sentences[num_sentences].text = malloc(strlen(text) + 1);
    if (sentences[num_sentences].text == NULL) {
        printf("Error: Out of memory.\n");
        return;
    }

    strcpy(sentences[num_sentences].text, text);
    sentences[num_sentences].length = strlen(text);

    num_sentences++;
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
    char input[MAX_SENTENCE_LENGTH];

    printf("Enter sentences (type 'done' when finished):\n");

    while (fgets(input, MAX_SENTENCE_LENGTH, stdin)!= NULL) {
        if (strcmp(input, "done") == 0) {
            break;
        }

        add_sentence(input);
    }

    print_sentences();

    free_sentences();

    return 0;
}