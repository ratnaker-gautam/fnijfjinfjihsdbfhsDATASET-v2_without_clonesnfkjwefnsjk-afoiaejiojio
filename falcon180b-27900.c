//Falcon-180B DATASET v1.0 Category: Text Summarizer ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_SENTENCE_LENGTH 100
#define MAX_SENTENCES 100
#define MAX_WORDS 1000

struct sentence {
    char text[MAX_SENTENCE_LENGTH];
    int length;
};

struct summary {
    int num_sentences;
    struct sentence sentences[MAX_SENTENCES];
};

void add_sentence(struct summary* summary, char* sentence) {
    if (summary->num_sentences >= MAX_SENTENCES) {
        return;
    }

    int length = strlen(sentence);
    if (length > MAX_SENTENCE_LENGTH) {
        length = MAX_SENTENCE_LENGTH;
    }

    strncpy(summary->sentences[summary->num_sentences].text, sentence, length);
    summary->sentences[summary->num_sentences].length = length;

    summary->num_sentences++;
}

void generate_summary(struct summary* summary, int num_words) {
    int total_sentence_length = 0;

    for (int i = 0; i < summary->num_sentences; i++) {
        total_sentence_length += summary->sentences[i].length;

        if (total_sentence_length >= num_words) {
            break;
        }
    }

    if (total_sentence_length < num_words) {
        printf("Summary too short. Please increase the number of words.\n");
        return;
    }

    printf("Summary:\n");

    for (int i = 0; i < summary->num_sentences; i++) {
        if (total_sentence_length - summary->sentences[i].length <= num_words) {
            printf("%s", summary->sentences[i].text);
        }
    }
}

int main() {
    struct summary summary = {0};

    char input[MAX_SENTENCE_LENGTH];

    printf("Enter text to summarize:\n");

    while (fgets(input, MAX_SENTENCE_LENGTH, stdin)!= NULL) {
        add_sentence(&summary, input);
    }

    int num_words;

    printf("Enter the number of words for the summary:\n");
    scanf("%d", &num_words);

    generate_summary(&summary, num_words);

    return 0;
}