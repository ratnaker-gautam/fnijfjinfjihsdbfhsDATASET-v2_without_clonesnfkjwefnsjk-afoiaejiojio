//Falcon-180B DATASET v1.0 Category: Text Summarizer ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_SENTENCE_LENGTH 1024
#define MAX_SENTENCES 1000
#define MIN_SENTENCE_LENGTH 5

typedef struct {
    char *text;
    int length;
} Sentence;

Sentence sentences[MAX_SENTENCES];
int num_sentences;

void add_sentence(char *new_sentence) {
    if (num_sentences >= MAX_SENTENCES) {
        printf("Error: Maximum number of sentences reached.\n");
        return;
    }

    int new_sentence_length = strlen(new_sentence);
    if (new_sentence_length < MIN_SENTENCE_LENGTH) {
        printf("Error: Sentence is too short.\n");
        return;
    }

    sentences[num_sentences].text = malloc(new_sentence_length + 1);
    if (sentences[num_sentences].text == NULL) {
        printf("Error: Memory allocation failed.\n");
        return;
    }

    strcpy(sentences[num_sentences].text, new_sentence);
    sentences[num_sentences].length = new_sentence_length;

    num_sentences++;
}

void print_sentences() {
    for (int i = 0; i < num_sentences; i++) {
        printf("%s (%d characters)\n", sentences[i].text, sentences[i].length);
    }
}

void free_sentences() {
    for (int i = 0; i < num_sentences; i++) {
        free(sentences[i].text);
    }
}

int main() {
    add_sentence("The quick brown fox jumps over the lazy dog.");
    add_sentence("Pack my box with five dozen liquor jugs.");

    print_sentences();

    free_sentences();

    return 0;
}