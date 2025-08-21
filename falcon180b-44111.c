//Falcon-180B DATASET v1.0 Category: Text Summarizer ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_SENTENCE_LENGTH 1000
#define SUMMARY_LENGTH 500
#define MIN_SENTENCE_LENGTH 10

struct sentence {
    char *text;
    int length;
};

struct sentence *sentences = NULL;
int num_sentences = 0;

void add_sentence(char *text) {
    int length = strlen(text);
    if (length >= MIN_SENTENCE_LENGTH) {
        struct sentence *new_sentence = malloc(sizeof(struct sentence));
        new_sentence->text = strdup(text);
        new_sentence->length = length;
        sentences = realloc(sentences, sizeof(struct sentence) * (num_sentences + 1));
        sentences[num_sentences] = *new_sentence;
        num_sentences++;
    }
}

void summarize() {
    int total_length = 0;
    for (int i = 0; i < num_sentences; i++) {
        total_length += sentences[i].length;
    }

    int max_sentences = total_length / SUMMARY_LENGTH;
    if (max_sentences == 0) {
        max_sentences = 1;
    }

    char *summary = malloc(SUMMARY_LENGTH * max_sentences);
    int summary_index = 0;

    for (int i = 0; i < num_sentences; i++) {
        int sentence_index = 0;
        while (sentence_index < sentences[i].length) {
            if (summary_index >= SUMMARY_LENGTH * max_sentences) {
                break;
            }
            summary[summary_index] = tolower(sentences[i].text[sentence_index]);
            sentence_index++;
            summary_index++;
        }
    }

    printf("Summary:\n%s\n", summary);
}

int main() {
    char input[MAX_SENTENCE_LENGTH];
    while (fgets(input, MAX_SENTENCE_LENGTH, stdin)!= NULL) {
        add_sentence(input);
    }
    summarize();
    return 0;
}