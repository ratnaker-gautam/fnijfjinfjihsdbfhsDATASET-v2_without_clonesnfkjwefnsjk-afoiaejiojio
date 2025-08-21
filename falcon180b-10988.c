//Falcon-180B DATASET v1.0 Category: Text Summarizer ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_SENTENCE_LENGTH 1000
#define MAX_SENTENCES 1000
#define MIN_SENTENCE_LENGTH 10

typedef struct {
    char text[MAX_SENTENCE_LENGTH];
    int length;
} Sentence;

int compare_sentences(const void *a, const void *b) {
    const Sentence *sentence_a = (const Sentence *)a;
    const Sentence *sentence_b = (const Sentence *)b;

    return strcmp(sentence_a->text, sentence_b->text);
}

int main() {
    FILE *input_file;
    char input_text[MAX_SENTENCE_LENGTH];
    int num_sentences = 0;
    Sentence sentences[MAX_SENTENCES];

    input_file = fopen("input.txt", "r");

    if (input_file == NULL) {
        printf("Error: could not open input file.\n");
        return 1;
    }

    while (fgets(input_text, MAX_SENTENCE_LENGTH, input_file)!= NULL) {
        char *token;
        int sentence_length = 0;

        sentences[num_sentences].length = 0;

        token = strtok(input_text, ",.?!;");
        while (token!= NULL && sentences[num_sentences].length < MAX_SENTENCE_LENGTH) {
            strcat(sentences[num_sentences].text, token);
            strcat(sentences[num_sentences].text, " ");
            sentence_length++;
            token = strtok(NULL, ",.?!;");
        }

        if (sentences[num_sentences].length >= MIN_SENTENCE_LENGTH) {
            num_sentences++;
        }
    }

    fclose(input_file);

    qsort(sentences, num_sentences, sizeof(Sentence), compare_sentences);

    for (int i = 0; i < num_sentences; i++) {
        printf("%s\n", sentences[i].text);
    }

    return 0;
}