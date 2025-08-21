//Falcon-180B DATASET v1.0 Category: Text Summarizer ; Style: cheerful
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
int num_sentences;

void add_sentence(char *s) {
    if (num_sentences >= MAX_SENTENCES) {
        printf("Error: Too many sentences.\n");
        exit(1);
    }
    sentences[num_sentences].text = strdup(s);
    sentences[num_sentences].length = strlen(s);
    num_sentences++;
}

int compare_sentences(const void *a, const void *b) {
    return (*(Sentence *)b).length - (*(Sentence *)a).length;
}

void summarize(int num_sentences_to_keep) {
    qsort(sentences, num_sentences, sizeof(Sentence), compare_sentences);

    int total_length = 0;
    for (int i = 0; i < num_sentences && total_length < MAX_SENTENCE_LENGTH; i++) {
        total_length += sentences[i].length;
        if (i < num_sentences_to_keep) {
            printf("%s ", sentences[i].text);
        }
    }
    printf("\n");
}

int main() {
    char input[MAX_SENTENCE_LENGTH];
    while (fgets(input, MAX_SENTENCE_LENGTH, stdin)!= NULL) {
        int length = strlen(input);
        if (length < MIN_SENTENCE_LENGTH || length >= MAX_SENTENCE_LENGTH) {
            printf("Error: Sentence must be between %d and %d characters long.\n", MIN_SENTENCE_LENGTH, MAX_SENTENCE_LENGTH);
            continue;
        }
        add_sentence(input);
    }

    int num_sentences_to_keep = num_sentences > 5? 5 : num_sentences;
    summarize(num_sentences_to_keep);

    return 0;
}