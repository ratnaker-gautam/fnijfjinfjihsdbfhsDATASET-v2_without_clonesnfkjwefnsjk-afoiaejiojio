//Falcon-180B DATASET v1.0 Category: Text Summarizer ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_SENTENCE_LENGTH 100
#define MAX_SENTENCES 1000
#define MIN_SENTENCE_LENGTH 5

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
    char input_text[1000000];
    int num_sentences = 0;
    int max_sentence_length = 0;
    Sentence sentences[MAX_SENTENCES];

    input_file = fopen("input.txt", "r");

    if (input_file == NULL) {
        printf("Error: could not open input file.\n");
        return 1;
    }

    fseek(input_file, 0, SEEK_END);
    int input_file_size = ftell(input_file);
    fseek(input_file, 0, SEEK_SET);

    fread(input_text, 1, input_file_size, input_file);
    fclose(input_file);

    char *token = strtok(input_text, ",.?!;:");

    while (token!= NULL) {
        int token_length = strlen(token);

        if (token_length >= MIN_SENTENCE_LENGTH) {
            if (num_sentences >= MAX_SENTENCES) {
                printf("Error: too many sentences.\n");
                return 1;
            }

            sentences[num_sentences].length = token_length;
            strncpy(sentences[num_sentences].text, token, MIN_SENTENCE_LENGTH);
            num_sentences++;

            if (token_length > max_sentence_length) {
                max_sentence_length = token_length;
            }
        }

        token = strtok(NULL, ",.?!;:");
    }

    qsort(sentences, num_sentences, sizeof(Sentence), compare_sentences);

    printf("Summary:\n");

    for (int i = 0; i < num_sentences; i++) {
        printf("%s\n", sentences[i].text);

        if (i >= 10) {
            break;
        }
    }

    return 0;
}