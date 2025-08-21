//Falcon-180B DATASET v1.0 Category: Text Summarizer ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_SENTENCE_LENGTH 1000
#define MAX_SENTENCES 1000
#define MIN_SENTENCE_LENGTH 5

typedef struct sentence {
    char text[MAX_SENTENCE_LENGTH];
    int length;
} Sentence;

typedef struct summary {
    int num_sentences;
    Sentence sentences[MAX_SENTENCES];
} Summary;

void tokenize(char* text, char delimiter, Sentence* sentence) {
    char* token = strtok(text, delimiter);
    int length = 0;

    while (token!= NULL) {
        if (length >= MAX_SENTENCE_LENGTH - 1) {
            break;
        }

        if (strlen(token) > 0 && isalnum(token[0])) {
            strncat(sentence->text, token, MAX_SENTENCE_LENGTH - length - 1);
            length += strlen(token);
        }

        token = strtok(NULL, delimiter);
    }

    sentence->length = length;
}

void generate_summary(Summary* summary, int num_sentences, Sentence* sentences) {
    for (int i = 0; i < num_sentences; i++) {
        if (i >= MAX_SENTENCES) {
            break;
        }

        Sentence* sentence = &sentences[i];
        if (sentence->length >= MIN_SENTENCE_LENGTH) {
            summary->sentences[summary->num_sentences++] = *sentence;
        }
    }
}

int main() {
    FILE* input_file = fopen("input.txt", "r");
    if (input_file == NULL) {
        printf("Error opening input file.\n");
        return 1;
    }

    char buffer[MAX_SENTENCE_LENGTH];
    Sentence current_sentence = {0};
    Summary summary = {0};

    while (fgets(buffer, MAX_SENTENCE_LENGTH, input_file)!= NULL) {
        tokenize(buffer, '. ', &current_sentence);
        if (current_sentence.length >= MIN_SENTENCE_LENGTH) {
            if (summary.num_sentences >= MAX_SENTENCES) {
                break;
            }

            summary.sentences[summary.num_sentences++] = current_sentence;
        }
    }

    generate_summary(&summary, summary.num_sentences, summary.sentences);

    for (int i = 0; i < summary.num_sentences; i++) {
        printf("%s\n", summary.sentences[i].text);
    }

    return 0;
}