//Falcon-180B DATASET v1.0 Category: Text Summarizer ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SENTENCES 1000
#define MAX_WORDS 100
#define MAX_SENTENCE_LEN 1000

struct sentence {
    char words[MAX_WORDS][MAX_SENTENCE_LEN];
    int num_words;
};

struct sentence sentences[MAX_SENTENCES];
int num_sentences = 0;

void add_sentence(char* sentence) {
    int len = strlen(sentence);
    if (len > MAX_SENTENCE_LEN) {
        printf("Error: Sentence too long.\n");
        return;
    }
    strcpy(sentences[num_sentences].words[0], sentence);
    sentences[num_sentences].num_words = 1;
    num_sentences++;
}

void print_sentences() {
    for (int i = 0; i < num_sentences; i++) {
        for (int j = 0; j < sentences[i].num_words; j++) {
            printf("%s ", sentences[i].words[j]);
        }
        printf("\n");
    }
}

void summarize() {
    int total_words = 0;
    for (int i = 0; i < num_sentences; i++) {
        total_words += sentences[i].num_words;
    }
    int max_sentences = total_words / 10;
    if (max_sentences == 0) {
        max_sentences = 1;
    }
    printf("Summary:\n");
    for (int i = 0; i < max_sentences && i < num_sentences; i++) {
        for (int j = 0; j < sentences[i].num_words; j++) {
            printf("%s ", sentences[i].words[j]);
        }
        printf("\n");
    }
}

int main() {
    char input[MAX_SENTENCE_LEN];
    while (fgets(input, MAX_SENTENCE_LEN, stdin)) {
        add_sentence(input);
    }
    print_sentences();
    summarize();
    return 0;
}