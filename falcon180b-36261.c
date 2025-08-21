//Falcon-180B DATASET v1.0 Category: Text Summarizer ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SENTENCE_LENGTH 100
#define MAX_SENTENCES 1000
#define SUMMARY_LENGTH 100

typedef struct sentence {
    char text[MAX_SENTENCE_LENGTH];
    int length;
} sentence;

typedef struct summary {
    char text[SUMMARY_LENGTH];
    int length;
} summary;

int num_sentences = 0;
sentence sentences[MAX_SENTENCES];

void add_sentence(char* sentence_text) {
    if (num_sentences >= MAX_SENTENCES) {
        printf("Error: maximum number of sentences reached.\n");
        exit(1);
    }

    strncpy(sentences[num_sentences].text, sentence_text, MAX_SENTENCE_LENGTH);
    sentences[num_sentences].length = strlen(sentence_text);
    num_sentences++;
}

int compare_sentences(const void* a, const void* b) {
    sentence* sentence_a = (sentence*) a;
    sentence* sentence_b = (sentence*) b;

    return strcmp(sentence_a->text, sentence_b->text);
}

void generate_summary() {
    qsort(sentences, num_sentences, sizeof(sentence), compare_sentences);

    summary summary;
    int summary_length = 0;

    for (int i = 0; i < num_sentences; i++) {
        strncat(summary.text, sentences[i].text, SUMMARY_LENGTH - summary_length);
        summary_length += sentences[i].length;

        if (summary_length >= SUMMARY_LENGTH) {
            break;
        }
    }

    printf("Summary: %s\n", summary.text);
}

int main() {
    char sentence_text[MAX_SENTENCE_LENGTH];

    while (fgets(sentence_text, MAX_SENTENCE_LENGTH, stdin)!= NULL) {
        add_sentence(sentence_text);
    }

    generate_summary();

    return 0;
}