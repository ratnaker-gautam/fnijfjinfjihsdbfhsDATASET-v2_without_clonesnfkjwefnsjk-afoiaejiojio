//Falcon-180B DATASET v1.0 Category: Text Summarizer ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_SENTENCE_LENGTH 1000
#define MAX_SENTENCES 1000

typedef struct {
    char *text;
    int length;
} Sentence;

Sentence sentences[MAX_SENTENCES];
int num_sentences = 0;

void add_sentence(char *text) {
    if (num_sentences >= MAX_SENTENCES) {
        printf("Error: too many sentences.\n");
        exit(1);
    }

    sentences[num_sentences].text = malloc(strlen(text) + 1);
    strcpy(sentences[num_sentences].text, text);
    sentences[num_sentences].length = strlen(text);

    num_sentences++;
}

void print_sentences() {
    for (int i = 0; i < num_sentences; i++) {
        printf("%s\n", sentences[i].text);
    }
}

void free_sentences() {
    for (int i = 0; i < num_sentences; i++) {
        free(sentences[i].text);
    }
}

int main() {
    char input_text[MAX_SENTENCE_LENGTH];

    printf("Enter text to summarize:\n");
    fgets(input_text, MAX_SENTENCE_LENGTH, stdin);

    char *token = strtok(input_text, ",.?!;");
    while (token!= NULL) {
        add_sentence(token);
        token = strtok(NULL, ",.?!;");
    }

    int total_words = 0;
    for (int i = 0; i < num_sentences; i++) {
        total_words += sentences[i].length;
    }

    int max_sentence_length = 0;
    for (int i = 0; i < num_sentences; i++) {
        if (sentences[i].length > max_sentence_length) {
            max_sentence_length = sentences[i].length;
        }
    }

    printf("Summary:\n");
    for (int i = 0; i < num_sentences; i++) {
        if (sentences[i].length == max_sentence_length) {
            printf("%s\n", sentences[i].text);
        }
    }

    free_sentences();

    return 0;
}