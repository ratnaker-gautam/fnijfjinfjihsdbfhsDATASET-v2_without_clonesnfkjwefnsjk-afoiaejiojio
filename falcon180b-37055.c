//Falcon-180B DATASET v1.0 Category: Text Summarizer ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_SENTENCE_LENGTH 1000
#define MAX_SENTENCES 100

typedef struct {
    char text[MAX_SENTENCE_LENGTH];
    int length;
} Sentence;

Sentence sentences[MAX_SENTENCES];
int num_sentences = 0;

void add_sentence(char* sentence) {
    if (num_sentences >= MAX_SENTENCES) {
        printf("Error: Maximum number of sentences reached.\n");
        return;
    }

    int length = strlen(sentence);
    if (length >= MAX_SENTENCE_LENGTH) {
        printf("Error: Sentence is too long.\n");
        return;
    }

    strcpy(sentences[num_sentences].text, sentence);
    sentences[num_sentences].length = length;
    num_sentences++;
}

void summarize(int num_keywords) {
    if (num_sentences == 0) {
        printf("No sentences to summarize.\n");
        return;
    }

    int total_length = 0;
    for (int i = 0; i < num_sentences; i++) {
        total_length += sentences[i].length;
    }

    int avg_sentence_length = total_length / num_sentences;
    int num_keywords_per_sentence = avg_sentence_length / num_keywords;

    for (int i = 0; i < num_sentences; i++) {
        int j = 0;
        char* keyword = strtok(sentences[i].text, " ");
        while (j < num_keywords_per_sentence && keyword!= NULL) {
            printf("%s ", keyword);
            j++;
            keyword = strtok(NULL, " ");
        }
        printf("\n");
    }
}

int main() {
    add_sentence("The quick brown fox jumps over the lazy dog.");
    add_sentence("The lazy dog is too lazy to move.");
    add_sentence("The quick brown fox is very quick.");
    summarize(3);

    return 0;
}