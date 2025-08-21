//Falcon-180B DATASET v1.0 Category: Text Summarizer ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 100
#define MAX_SENTENCE_LENGTH 1000
#define MAX_SENTENCES 100

struct sentence {
    char words[MAX_SENTENCE_LENGTH];
    int length;
};

struct summary {
    char text[MAX_WORD_LENGTH];
    int num_sentences;
    struct sentence sentences[MAX_SENTENCES];
};

void add_sentence(struct summary* summary, const char* sentence) {
    int i;
    for (i = 0; i < summary->num_sentences; i++) {
        if (strcmp(summary->sentences[i].words, sentence) == 0) {
            return;
        }
    }
    strcpy(summary->sentences[summary->num_sentences].words, sentence);
    summary->sentences[summary->num_sentences].length = strlen(sentence);
    summary->num_sentences++;
}

void add_word(struct summary* summary, const char* word) {
    int i;
    for (i = 0; i < summary->num_sentences; i++) {
        if (strcmp(summary->sentences[i].words, word) == 0) {
            return;
        }
    }
    strcpy(summary->text, word);
    summary->num_sentences = 1;
}

void generate_summary(struct summary* summary, int num_sentences) {
    int i;
    for (i = 0; i < num_sentences; i++) {
        add_sentence(summary, summary->sentences[i].words);
    }
}

int main() {
    FILE* input_file;
    char* line = NULL;
    size_t len = 0;
    ssize_t read;
    struct summary summary;
    int num_sentences = 0;

    input_file = fopen("input.txt", "r");
    if (input_file == NULL) {
        fprintf(stderr, "Error: Could not open input file.\n");
        return 1;
    }

    while ((read = getline(&line, &len, input_file))!= -1) {
        if (read > 0) {
            char* word = strtok(line, " ");
            while (word!= NULL) {
                add_word(&summary, word);
                word = strtok(NULL, " ");
            }
            num_sentences++;
        }
    }

    generate_summary(&summary, num_sentences);

    printf("Summary:\n");
    printf("---------\n");
    printf("%s\n", summary.text);

    fclose(input_file);

    return 0;
}