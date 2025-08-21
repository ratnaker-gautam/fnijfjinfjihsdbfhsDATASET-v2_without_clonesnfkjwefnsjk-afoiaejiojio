//Falcon-180B DATASET v1.0 Category: Text Summarizer ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_SENTENCE_LENGTH 1000
#define MAX_SENTENCES 1000
#define MIN_SENTENCE_LENGTH 5

typedef struct {
    char* text;
    int length;
} Sentence;

Sentence sentences[MAX_SENTENCES];
int num_sentences;

void add_sentence(char* sentence) {
    if (num_sentences >= MAX_SENTENCES) {
        printf("Error: Maximum number of sentences reached.\n");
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

int compare_sentences(const void* a, const void* b) {
    Sentence* sentence_a = (Sentence*)a;
    Sentence* sentence_b = (Sentence*)b;

    return sentence_a->length - sentence_b->length;
}

void summarize(int num_sentences_to_keep) {
    qsort(sentences, num_sentences, sizeof(Sentence), compare_sentences);

    int num_kept_sentences = 0;
    for (int i = 0; i < num_sentences && num_kept_sentences < num_sentences_to_keep; i++) {
        printf("%s", sentences[i].text);
        num_kept_sentences++;
    }

    printf("\n");
}

int main() {
    add_sentence("The quick brown fox jumps over the lazy dog.");
    add_sentence("The lazy dog is sleeping.");
    add_sentence("The quick brown fox is running.");
    add_sentence("The quick brown fox is tired.");

    summarize(3);

    return 0;
}