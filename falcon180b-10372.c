//Falcon-180B DATASET v1.0 Category: Text Summarizer ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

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
        printf("Error: Sentence is too short.\n");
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

void summarize_text() {
    int total_length = 0;
    for (int i = 0; i < num_sentences; i++) {
        total_length += sentences[i].length;
    }

    int summary_length = total_length / 5;
    if (summary_length < MIN_SENTENCE_LENGTH) {
        summary_length = MIN_SENTENCE_LENGTH;
    }

    char *summary = malloc(summary_length + 1);
    summary[0] = '\0';

    int j = 0;
    for (int i = 0; i < num_sentences; i++) {
        int k = 0;
        while (k < sentences[i].length && j < summary_length) {
            if (isalpha(sentences[i].text[k])) {
                summary[j++] = tolower(sentences[i].text[k]);
            }
            k++;
        }
    }

    summary[j] = '\0';

    printf("Summary:\n%s\n", summary);
}

int main() {
    char input[MAX_SENTENCE_LENGTH];

    while (fgets(input, MAX_SENTENCE_LENGTH, stdin)!= NULL) {
        input[strcspn(input, "\n")] = '\0';

        if (strlen(input) > 0) {
            add_sentence(input);
        }
    }

    print_sentences();
    summarize_text();

    return 0;
}