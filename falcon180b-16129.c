//Falcon-180B DATASET v1.0 Category: Text Summarizer ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_SENTENCE_LENGTH 100
#define MAX_SENTENCES 1000

typedef struct {
    char* text;
    int length;
} Sentence;

Sentence sentences[MAX_SENTENCES];
int num_sentences = 0;

void add_sentence(char* sentence_text) {
    if (num_sentences >= MAX_SENTENCES) {
        printf("Error: Maximum number of sentences reached.\n");
        return;
    }

    int sentence_length = strlen(sentence_text);
    if (sentence_length > MAX_SENTENCE_LENGTH) {
        printf("Error: Sentence is too long.\n");
        return;
    }

    sentences[num_sentences].text = malloc(sentence_length + 1);
    strcpy(sentences[num_sentences].text, sentence_text);
    sentences[num_sentences].length = sentence_length;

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
    char input_text[100000];
    printf("Enter text to summarize:\n");
    fgets(input_text, sizeof(input_text), stdin);

    char* token = strtok(input_text, ",.?!;:");
    while (token!= NULL) {
        add_sentence(token);
        token = strtok(NULL, ",.?!;:");
    }

    print_sentences();

    free_sentences();

    return 0;
}