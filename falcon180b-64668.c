//Falcon-180B DATASET v1.0 Category: Text Summarizer ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_SENTENCE_LENGTH 100
#define MAX_SENTENCES 1000
#define MIN_SENTENCE_LENGTH 5

typedef struct {
    char *text;
    int length;
} Sentence;

Sentence sentences[MAX_SENTENCES];
int num_sentences = 0;

void add_sentence(char *text) {
    if (num_sentences >= MAX_SENTENCES) {
        printf("Error: Too many sentences.\n");
        return;
    }
    int length = strlen(text);
    if (length < MIN_SENTENCE_LENGTH) {
        printf("Error: Sentence is too short.\n");
        return;
    }
    sentences[num_sentences] = (Sentence) {
       .text = malloc(length + 1),
       .length = length
    };
    strcpy(sentences[num_sentences].text, text);
    num_sentences++;
}

void summarize() {
    if (num_sentences == 0) {
        printf("No sentences to summarize.\n");
        return;
    }
    int total_length = 0;
    for (int i = 0; i < num_sentences; i++) {
        total_length += sentences[i].length;
    }
    int max_summary_length = total_length / num_sentences;
    char *summary = malloc(max_summary_length + 1);
    summary[0] = '\0';
    for (int i = 0; i < num_sentences; i++) {
        strcat(summary, sentences[i].text);
        if (strlen(summary) >= max_summary_length) {
            break;
        }
    }
    printf("Summary:\n%s\n", summary);
    free(summary);
}

int main() {
    char input[MAX_SENTENCE_LENGTH];
    while (fgets(input, MAX_SENTENCE_LENGTH, stdin)!= NULL) {
        input[strcspn(input, "\n")] = '\0';
        add_sentence(input);
    }
    summarize();
    return 0;
}