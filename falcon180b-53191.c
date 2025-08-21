//Falcon-180B DATASET v1.0 Category: Text Summarizer ; Style: peaceful
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_SENTENCE_LENGTH 1024
#define MAX_SENTENCES 1000
#define MIN_SENTENCE_LENGTH 10

typedef struct sentence_t {
    char *text;
    int length;
} sentence_t;

typedef struct summary_t {
    int num_sentences;
    sentence_t *sentences;
} summary_t;

void add_sentence(summary_t *summary, char *sentence) {
    int length = strlen(sentence);
    if (length >= MIN_SENTENCE_LENGTH) {
        if (summary->num_sentences >= MAX_SENTENCES) {
            printf("Sorry, summary limit reached.\n");
            return;
        }
        sentence_t *new_sentence = malloc(sizeof(sentence_t));
        new_sentence->text = strdup(sentence);
        new_sentence->length = length;
        summary->sentences = realloc(summary->sentences, sizeof(sentence_t) * ++summary->num_sentences);
        summary->sentences[summary->num_sentences - 1] = *new_sentence;
        free(new_sentence);
    } else {
        printf("Sorry, sentence too short.\n");
    }
}

void print_summary(summary_t *summary) {
    if (summary->num_sentences == 0) {
        printf("No sentences added.\n");
        return;
    }
    int total_length = 0;
    for (int i = 0; i < summary->num_sentences; i++) {
        total_length += summary->sentences[i].length;
    }
    int avg_length = total_length / summary->num_sentences;
    printf("Summary:\n");
    for (int i = 0; i < summary->num_sentences; i++) {
        if (summary->sentences[i].length > avg_length) {
            printf("%s\n", summary->sentences[i].text);
        } else {
            printf("%s ", summary->sentences[i].text);
        }
    }
    printf("\n");
}

int main() {
    summary_t summary = {0};
    char input[MAX_SENTENCE_LENGTH];
    while (fgets(input, MAX_SENTENCE_LENGTH, stdin)!= NULL) {
        add_sentence(&summary, input);
    }
    print_summary(&summary);
    free(summary.sentences);
    return 0;
}