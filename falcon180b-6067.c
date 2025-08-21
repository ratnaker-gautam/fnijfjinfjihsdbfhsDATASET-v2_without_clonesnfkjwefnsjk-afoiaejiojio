//Falcon-180B DATASET v1.0 Category: Text Summarizer ; Style: future-proof
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_SENTENCE_LENGTH 1000
#define MAX_SENTENCES 1000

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

    sentences[num_sentences].text = strdup(text);
    sentences[num_sentences].length = strlen(text);

    num_sentences++;
}

void remove_punctuation(char *text) {
    int i, j;

    for (i = 0, j = 0; i < strlen(text); i++) {
        if (!isspace(text[i]) &&!ispunct(text[i])) {
            text[j++] = tolower(text[i]);
        }
    }

    text[j] = '\0';
}

void summarize_text() {
    int i, j;
    char *summary = malloc(MAX_SENTENCE_LENGTH * sizeof(char));
    int summary_length = 0;

    for (i = 0; i < num_sentences; i++) {
        remove_punctuation(sentences[i].text);

        for (j = 0; j < strlen(sentences[i].text); j++) {
            if (summary_length >= MAX_SENTENCE_LENGTH) {
                break;
            }

            strncat(summary, sentences[i].text + j, 1);
            summary_length++;
        }

        if (summary_length >= MAX_SENTENCE_LENGTH) {
            break;
        }
    }

    printf("Summary:\n%s\n", summary);
    free(summary);
}

int main() {
    char input[MAX_SENTENCE_LENGTH];

    printf("Enter text to summarize:\n");

    while (fgets(input, MAX_SENTENCE_LENGTH, stdin)!= NULL) {
        add_sentence(input);
    }

    summarize_text();

    return 0;
}