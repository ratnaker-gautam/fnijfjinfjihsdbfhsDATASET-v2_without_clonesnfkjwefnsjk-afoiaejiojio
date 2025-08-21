//Falcon-180B DATASET v1.0 Category: Text Summarizer ; Style: synchronous
/* C Text Summarizer */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_SENTENCE_LENGTH 100
#define MAX_SENTENCES 1000
#define SUMMARY_LENGTH 200

typedef struct {
    char sentence[MAX_SENTENCE_LENGTH];
    int length;
} Sentence;

Sentence sentences[MAX_SENTENCES];
int num_sentences = 0;

void add_sentence(char* sentence) {
    if (num_sentences >= MAX_SENTENCES) {
        printf("Error: maximum number of sentences reached.\n");
        return;
    }

    int length = strlen(sentence);
    if (length > MAX_SENTENCE_LENGTH) {
        printf("Error: sentence too long.\n");
        return;
    }

    strcpy(sentences[num_sentences].sentence, sentence);
    sentences[num_sentences].length = length;
    num_sentences++;
}

void generate_summary() {
    if (num_sentences == 0) {
        printf("Error: no sentences to summarize.\n");
        return;
    }

    int total_length = 0;
    for (int i = 0; i < num_sentences; i++) {
        total_length += sentences[i].length;
    }

    int summary_length = (int) (SUMMARY_LENGTH * (float) total_length / (float) num_sentences);

    char summary[SUMMARY_LENGTH];
    summary[0] = '\0';
    int summary_index = 0;

    for (int i = 0; i < num_sentences; i++) {
        int sentence_length = sentences[i].length;
        char* sentence = sentences[i].sentence;

        for (int j = 0; j < sentence_length; j++) {
            if (isalpha(sentence[j])) {
                summary_index += sprintf(&summary[summary_index], "%c", tolower(sentence[j]));
            }
        }

        summary_index += sprintf(&summary[summary_index], " ");
    }

    printf("Summary:\n%s\n", summary);
}

int main() {
    add_sentence("The quick brown fox jumps over the lazy dog. ");
    add_sentence("The lazy dog is sleeping. ");
    add_sentence("The quick brown fox is running. ");

    generate_summary();

    return 0;
}