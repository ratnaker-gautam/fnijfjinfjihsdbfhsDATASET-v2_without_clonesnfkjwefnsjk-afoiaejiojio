//Falcon-180B DATASET v1.0 Category: Text Summarizer ; Style: recursive
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

#define MAX_SENTENCE_LENGTH 1000
#define MAX_SENTENCES 1000
#define SUMMARY_LENGTH 500

struct sentence {
    char text[MAX_SENTENCE_LENGTH];
    int length;
};

struct sentence sentences[MAX_SENTENCES];
int num_sentences = 0;

void add_sentence(char* sentence) {
    if (num_sentences >= MAX_SENTENCES) {
        printf("Error: too many sentences\n");
        return;
    }
    int length = strlen(sentence);
    if (length >= MAX_SENTENCE_LENGTH) {
        printf("Error: sentence too long\n");
        return;
    }
    strcpy(sentences[num_sentences].text, sentence);
    sentences[num_sentences].length = length;
    num_sentences++;
}

void summarize(int depth, int start, int end) {
    if (start >= end) {
        return;
    }
    int mid = (start + end) / 2;
    char* sentence = sentences[mid].text;
    int length = sentences[mid].length;
    if (depth == 1) {
        printf("%.*s...\n", length, sentence);
    } else {
        printf("%.*s ", length, sentence);
    }
    summarize(depth - 1, start, mid - 1);
    summarize(depth - 1, mid + 1, end);
}

int main() {
    char input[MAX_SENTENCE_LENGTH];
    while (fgets(input, MAX_SENTENCE_LENGTH, stdin)) {
        add_sentence(input);
    }
    summarize(SUMMARY_LENGTH, 0, num_sentences - 1);
    return 0;
}