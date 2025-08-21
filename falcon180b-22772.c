//Falcon-180B DATASET v1.0 Category: Text Summarizer ; Style: introspective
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
    int num_sentences;
    struct sentence sentences[MAX_SENTENCES];
};

void add_sentence(struct summary *summary, char *sentence) {
    int i;
    for (i = 0; i < summary->num_sentences; i++) {
        if (strcmp(summary->sentences[i].text, sentence) == 0) {
            return;
        }
    }
    strcpy(summary->sentences[summary->num_sentences].text, sentence);
    summary->sentences[summary->num_sentences].length = strlen(sentence);
    summary->num_sentences++;
}

void print_summary(struct summary *summary) {
    int i;
    for (i = 0; i < summary->num_sentences; i++) {
        printf("%s\n", summary->sentences[i].text);
    }
}

int main() {
    FILE *input_file;
    char input_buffer[MAX_SENTENCE_LENGTH];
    char *token;
    struct summary summary = {0};

    input_file = fopen("input.txt", "r");
    if (input_file == NULL) {
        printf("Error: could not open input file.\n");
        return 1;
    }

    while (fgets(input_buffer, MAX_SENTENCE_LENGTH, input_file)!= NULL) {
        token = strtok(input_buffer, ",.?!;:");
        while (token!= NULL) {
            add_sentence(&summary, token);
            token = strtok(NULL, ",.?!;:");
        }
    }

    fclose(input_file);

    print_summary(&summary);

    return 0;
}