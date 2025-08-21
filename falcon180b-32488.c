//Falcon-180B DATASET v1.0 Category: Text Summarizer ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_SENTENCE_LENGTH 1000
#define MAX_SENTENCES 100

typedef struct {
    char text[MAX_SENTENCE_LENGTH];
    int length;
} Sentence;

int is_stop_word(char *word) {
    int i;
    for (i = 0; i < strlen(word); i++) {
        if (!isalpha(word[i])) {
            return 1;
        }
    }
    return 0;
}

int compare_sentences(const void *a, const void *b) {
    Sentence *sentence_a = (Sentence *)a;
    Sentence *sentence_b = (Sentence *)b;

    return strcmp(sentence_a->text, sentence_b->text);
}

void print_sentences(Sentence sentences[], int num_sentences) {
    int i;
    for (i = 0; i < num_sentences; i++) {
        printf("%s\n", sentences[i].text);
    }
}

int main() {
    FILE *input_file;
    char input_text[MAX_SENTENCE_LENGTH];
    char *token;
    Sentence sentences[MAX_SENTENCES];
    int num_sentences = 0;
    int sentence_length = 0;

    input_file = fopen("input.txt", "r");

    if (input_file == NULL) {
        printf("Error opening input file.\n");
        return 1;
    }

    while (fgets(input_text, MAX_SENTENCE_LENGTH, input_file)!= NULL) {
        token = strtok(input_text, ",.?!;:");

        while (token!= NULL) {
            if (sentence_length >= MAX_SENTENCE_LENGTH) {
                printf("Error: sentence too long.\n");
                return 1;
            }

            if (is_stop_word(token)) {
                token = strtok(NULL, ",.?!;:");
                continue;
            }

            strcat(sentences[num_sentences].text, token);
            sentence_length += strlen(token);
            sentence_length++; // account for space between words

            if (num_sentences >= MAX_SENTENCES) {
                printf("Error: too many sentences.\n");
                return 1;
            }

            num_sentences++;

            token = strtok(NULL, ",.?!;:");
        }
    }

    fclose(input_file);

    qsort(sentences, num_sentences, sizeof(Sentence), compare_sentences);

    print_sentences(sentences, num_sentences);

    return 0;
}