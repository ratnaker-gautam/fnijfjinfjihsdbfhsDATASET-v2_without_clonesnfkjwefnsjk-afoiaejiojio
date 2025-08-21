//Falcon-180B DATASET v1.0 Category: Text Summarizer ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_SENTENCE_LENGTH 1000
#define MAX_SENTENCES 1000

struct sentence {
    char text[MAX_SENTENCE_LENGTH];
    int length;
};

struct summary {
    struct sentence sentences[MAX_SENTENCES];
    int num_sentences;
};

void add_sentence(struct summary *summary, char *sentence) {
    if (summary->num_sentences >= MAX_SENTENCES) {
        printf("Error: Maximum number of sentences reached.\n");
        return;
    }

    int length = strlen(sentence);
    if (length >= MAX_SENTENCE_LENGTH) {
        printf("Error: Sentence too long.\n");
        return;
    }

    strcpy(summary->sentences[summary->num_sentences].text, sentence);
    summary->sentences[summary->num_sentences].length = length;
    summary->num_sentences++;
}

void generate_summary(struct summary *summary, int max_summary_length) {
    int i, j, k;
    int total_length = 0;

    for (i = 0; i < summary->num_sentences; i++) {
        total_length += summary->sentences[i].length + 1; // +1 for space between sentences
    }

    if (total_length <= max_summary_length) {
        printf("Summary:\n");
        for (i = 0; i < summary->num_sentences; i++) {
            printf("%s ", summary->sentences[i].text);
        }
    } else {
        printf("Error: Summary too long.\n");
    }
}

int main() {
    struct summary summary;
    summary.num_sentences = 0;

    char input[MAX_SENTENCE_LENGTH];
    printf("Enter sentences (type 'done' when finished):\n");

    while (fgets(input, MAX_SENTENCE_LENGTH, stdin)!= NULL) {
        if (strcmp(input, "done") == 0) {
            break;
        }

        char *sentence = strtok(input, " \n");
        while (sentence!= NULL) {
            add_sentence(&summary, sentence);
            sentence = strtok(NULL, " \n");
        }
    }

    int max_summary_length;
    printf("Enter maximum summary length: ");
    scanf("%d", &max_summary_length);

    generate_summary(&summary, max_summary_length);

    return 0;
}