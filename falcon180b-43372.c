//Falcon-180B DATASET v1.0 Category: Text Summarizer ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_INPUT_LENGTH 1000
#define MAX_SENTENCE_LENGTH 100
#define MAX_SENTENCES 100

typedef struct {
    char text[MAX_INPUT_LENGTH];
    int length;
} Input;

typedef struct {
    char text[MAX_SENTENCE_LENGTH];
    int length;
} Sentence;

typedef struct {
    Sentence sentences[MAX_SENTENCES];
    int count;
} Summary;

void initialize_sentences(Summary *summary) {
    summary->count = 0;
}

void add_sentence(Summary *summary, Sentence sentence) {
    if (summary->count >= MAX_SENTENCES) {
        printf("Maximum sentence limit reached.\n");
        return;
    }
    summary->sentences[summary->count] = sentence;
    summary->count++;
}

void print_summary(Summary summary) {
    printf("Summary:\n");
    for (int i = 0; i < summary.count; i++) {
        printf("%s\n", summary.sentences[i].text);
    }
}

int main() {
    Input input;
    Summary summary;

    initialize_sentences(&summary);

    printf("Enter the text to be summarized:\n");
    fgets(input.text, MAX_INPUT_LENGTH, stdin);
    input.length = strlen(input.text);

    char *token = strtok(input.text, ".\n");
    while (token!= NULL) {
        Sentence sentence;
        strcpy(sentence.text, token);
        sentence.length = strlen(token);
        add_sentence(&summary, sentence);
        token = strtok(NULL, ".\n");
    }

    print_summary(summary);

    return 0;
}