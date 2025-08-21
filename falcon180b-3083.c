//Falcon-180B DATASET v1.0 Category: Text Summarizer ; Style: retro
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_SENTENCE_LENGTH 100
#define MAX_SENTENCES 1000

typedef struct sentence {
    char text[MAX_SENTENCE_LENGTH];
    int length;
} Sentence;

typedef struct summary {
    Sentence sentences[MAX_SENTENCES];
    int num_sentences;
} Summary;

void add_sentence(Summary *summary, char *text) {
    if (summary->num_sentences >= MAX_SENTENCES) {
        printf("Error: Maximum number of sentences reached.\n");
        return;
    }

    Sentence sentence;
    strncpy(sentence.text, text, MAX_SENTENCE_LENGTH);
    sentence.length = strlen(text);

    summary->sentences[summary->num_sentences] = sentence;
    summary->num_sentences++;
}

void generate_summary(Summary *summary, int max_length) {
    if (summary->num_sentences == 0) {
        printf("Error: No sentences to summarize.\n");
        return;
    }

    int total_length = 0;
    int num_sentences = 0;

    for (int i = 0; i < summary->num_sentences; i++) {
        Sentence sentence = summary->sentences[i];
        total_length += sentence.length;

        if (total_length > max_length) {
            break;
        }

        num_sentences++;
    }

    printf("Summary:\n");
    for (int i = 0; i < num_sentences; i++) {
        Sentence sentence = summary->sentences[i];
        printf("%s\n", sentence.text);
    }
}

int main() {
    Summary summary;
    memset(&summary, 0, sizeof(Summary));

    char input_text[MAX_SENTENCE_LENGTH];
    while (fgets(input_text, MAX_SENTENCE_LENGTH, stdin)!= NULL) {
        add_sentence(&summary, input_text);
    }

    int max_length;
    printf("Enter maximum summary length: ");
    scanf("%d", &max_length);

    generate_summary(&summary, max_length);

    return 0;
}