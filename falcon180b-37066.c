//Falcon-180B DATASET v1.0 Category: Text Summarizer ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_SENTENCE_LENGTH 1000
#define MAX_SENTENCES 1000

typedef struct {
    char *text;
    int length;
} sentence_t;

sentence_t sentences[MAX_SENTENCES];
int num_sentences;

void add_sentence(char *text) {
    if (num_sentences >= MAX_SENTENCES) {
        printf("Error: Maximum number of sentences reached.\n");
        return;
    }

    int length = strlen(text);
    if (length > MAX_SENTENCE_LENGTH) {
        printf("Error: Sentence too long.\n");
        return;
    }

    sentences[num_sentences].text = malloc(length + 1);
    strcpy(sentences[num_sentences].text, text);
    sentences[num_sentences].length = length;

    num_sentences++;
}

void print_sentences() {
    for (int i = 0; i < num_sentences; i++) {
        printf("%d: %s\n", i + 1, sentences[i].text);
    }
}

int main() {
    char text[MAX_SENTENCE_LENGTH];
    int length;

    printf("Enter text to summarize:\n");
    fgets(text, MAX_SENTENCE_LENGTH, stdin);
    length = strlen(text);

    char *token = strtok(text, ",.?!;:");
    while (token!= NULL) {
        add_sentence(token);
        token = strtok(NULL, ",.?!;:");
    }

    print_sentences();

    return 0;
}