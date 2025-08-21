//Falcon-180B DATASET v1.0 Category: Text Summarizer ; Style: careful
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

void add_sentence(char *text) {
    if (num_sentences >= MAX_SENTENCES) {
        printf("Error: Maximum number of sentences reached.\n");
        return;
    }

    int length = strlen(text);
    if (length < MIN_SENTENCE_LENGTH) {
        printf("Error: Sentence too short.\n");
        return;
    }

    sentences[num_sentences].text = malloc(length + 1);
    strcpy(sentences[num_sentences].text, text);
    sentences[num_sentences].length = length;

    num_sentences++;
}

void print_sentences() {
    for (int i = 0; i < num_sentences; i++) {
        printf("%s (%d characters)\n", sentences[i].text, sentences[i].length);
    }
}

void free_sentences() {
    for (int i = 0; i < num_sentences; i++) {
        free(sentences[i].text);
    }
}

int main() {
    char input[MAX_SENTENCE_LENGTH];

    while (true) {
        printf("Enter a sentence (or type 'done' to finish):\n");
        fgets(input, MAX_SENTENCE_LENGTH, stdin);

        if (strcmp(input, "done") == 0) {
            break;
        }

        char *token = strtok(input, ",.?!;:");
        while (token!= NULL) {
            add_sentence(token);
            token = strtok(NULL, ",.?!;:");
        }
    }

    print_sentences();

    free_sentences();

    return 0;
}