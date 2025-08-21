//Falcon-180B DATASET v1.0 Category: Text Summarizer ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_SENTENCE_LENGTH 1000
#define MAX_SENTENCES 100

typedef struct {
    char* text;
    int length;
} Sentence;

Sentence sentences[MAX_SENTENCES];
int num_sentences;

void add_sentence(char* s) {
    if (num_sentences >= MAX_SENTENCES) {
        printf("Error: Too many sentences.\n");
        return;
    }
    sentences[num_sentences].text = strdup(s);
    sentences[num_sentences].length = strlen(s);
    num_sentences++;
}

int compare_sentences(const void* a, const void* b) {
    Sentence* s1 = (Sentence*)a;
    Sentence* s2 = (Sentence*)b;
    return strcmp(s1->text, s2->text);
}

void summarize_text() {
    qsort(sentences, num_sentences, sizeof(Sentence), compare_sentences);
    int total_length = 0;
    for (int i = 0; i < num_sentences; i++) {
        total_length += sentences[i].length;
        if (total_length >= MAX_SENTENCE_LENGTH) {
            break;
        }
    }
    printf("Summary:\n");
    for (int i = 0; i < num_sentences && total_length < MAX_SENTENCE_LENGTH; i++) {
        printf("%s ", sentences[i].text);
        total_length += sentences[i].length;
        if (total_length >= MAX_SENTENCE_LENGTH) {
            break;
        }
        printf("\n");
    }
}

int main() {
    char buffer[MAX_SENTENCE_LENGTH];
    while (fgets(buffer, MAX_SENTENCE_LENGTH, stdin)!= NULL) {
        char* sentence = strtok(buffer, ",.?!;:");
        while (sentence!= NULL) {
            add_sentence(sentence);
            sentence = strtok(NULL, ",.?!;:");
        }
    }
    summarize_text();
    return 0;
}