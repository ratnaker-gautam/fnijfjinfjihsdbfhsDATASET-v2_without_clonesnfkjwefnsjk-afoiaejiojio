//Falcon-180B DATASET v1.0 Category: Text Summarizer ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SENTENCE_LENGTH 100
#define MAX_SENTENCES 1000

struct sentence {
    char text[MAX_SENTENCE_LENGTH];
    int length;
};

struct summary {
    struct sentence sentences[MAX_SENTENCES];
    int num_sentences;
};

void add_sentence(struct summary *summary, char *sentence) {
    if (summary->num_sentences >= MAX_SENTENCES) {
        printf("Error: Maximum number of sentences reached.\n");
        return;
    }

    int length = strlen(sentence);
    if (length >= MAX_SENTENCE_LENGTH) {
        printf("Error: Sentence is too long.\n");
        return;
    }

    strcpy(summary->sentences[summary->num_sentences].text, sentence);
    summary->sentences[summary->num_sentences].length = length;
    summary->num_sentences++;
}

void print_sentence(struct sentence sentence) {
    printf("%s (%d characters)\n", sentence.text, sentence.length);
}

void print_summary(struct summary summary) {
    printf("Summary:\n");
    for (int i = 0; i < summary.num_sentences; i++) {
        print_sentence(summary.sentences[i]);
    }
}

int main() {
    struct summary summary;
    summary.num_sentences = 0;

    char input[MAX_SENTENCE_LENGTH];
    while (fgets(input, MAX_SENTENCE_LENGTH, stdin)!= NULL) {
        add_sentence(&summary, input);
    }

    print_summary(summary);

    return 0;
}