//Falcon-180B DATASET v1.0 Category: Text Summarizer ; Style: sophisticated
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

#define MAX_SENTENCE_LENGTH 1000
#define MAX_SENTENCES 1000
#define MIN_SENTENCE_LENGTH 10

typedef struct {
    char *text;
    int length;
} Sentence;

Sentence sentences[MAX_SENTENCES];
int num_sentences = 0;

void add_sentence(char *sentence) {
    if (num_sentences >= MAX_SENTENCES) {
        printf("Error: Too many sentences.\n");
        return;
    }

    int length = strlen(sentence);
    if (length < MIN_SENTENCE_LENGTH) {
        printf("Error: Sentence is too short.\n");
        return;
    }

    sentences[num_sentences].text = malloc(length + 1);
    if (sentences[num_sentences].text == NULL) {
        printf("Error: Out of memory.\n");
        return;
    }

    strcpy(sentences[num_sentences].text, sentence);
    sentences[num_sentences].length = length;

    num_sentences++;
}

void remove_sentence(int index) {
    if (index < 0 || index >= num_sentences) {
        printf("Error: Invalid sentence index.\n");
        return;
    }

    free(sentences[index].text);

    for (int i = index; i < num_sentences - 1; i++) {
        sentences[i] = sentences[i + 1];
    }

    num_sentences--;
}

void print_sentences() {
    for (int i = 0; i < num_sentences; i++) {
        printf("%s (%d characters)\n", sentences[i].text, sentences[i].length);
    }
}

int main() {
    add_sentence("The quick brown fox jumps over the lazy dog.");
    add_sentence("Sphinx of black quartz, judge my vow!");
    print_sentences();

    remove_sentence(1);
    print_sentences();

    return 0;
}