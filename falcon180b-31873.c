//Falcon-180B DATASET v1.0 Category: Text Summarizer ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_SENTENCE_LENGTH 100
#define MAX_SENTENCES 1000

typedef struct {
    char text[MAX_SENTENCE_LENGTH];
    int length;
} Sentence;

void read_sentences(Sentence sentences[], int max_sentences) {
    FILE *file = fopen("input.txt", "r");
    if (file == NULL) {
        printf("Error: input file not found.\n");
        exit(1);
    }

    int num_sentences = 0;
    while (fgets(sentences[num_sentences].text, MAX_SENTENCE_LENGTH, file)!= NULL) {
        sentences[num_sentences].length = strlen(sentences[num_sentences].text);
        num_sentences++;
        if (num_sentences >= max_sentences) {
            break;
        }
    }

    fclose(file);
}

void tokenize_sentences(Sentence sentences[], int num_sentences) {
    for (int i = 0; i < num_sentences; i++) {
        char *token = strtok(sentences[i].text, ",.?!;:");
        while (token!= NULL) {
            printf("%s ", token);
            token = strtok(NULL, ",.?!;:");
        }
        printf("\n");
    }
}

void summarize_sentences(Sentence sentences[], int num_sentences, int max_summary_length) {
    int summary_length = 0;
    for (int i = 0; i < num_sentences; i++) {
        if (summary_length >= max_summary_length) {
            break;
        }

        char *token = strtok(sentences[i].text, ",.?!;:");
        while (token!= NULL) {
            if (isalpha(token[0])) {
                printf("%s ", token);
                summary_length += strlen(token) + 1;
            }
            token = strtok(NULL, ",.?!;:");
        }
    }
}

int main() {
    Sentence sentences[MAX_SENTENCES];
    read_sentences(sentences, MAX_SENTENCES);

    printf("Original text:\n");
    tokenize_sentences(sentences, MAX_SENTENCES);

    int max_summary_length = 100;
    printf("Summary (%d words):\n", max_summary_length);
    summarize_sentences(sentences, MAX_SENTENCES, max_summary_length);

    return 0;
}