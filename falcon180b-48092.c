//Falcon-180B DATASET v1.0 Category: Text Summarizer ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_SENTENCE_LENGTH 1000
#define SUMMARY_LENGTH 200

typedef struct {
    char text[MAX_SENTENCE_LENGTH];
    int length;
} Sentence;

int compare_sentences(const void *a, const void *b) {
    const Sentence *sentence_a = (const Sentence *)a;
    const Sentence *sentence_b = (const Sentence *)b;

    return strcmp(sentence_a->text, sentence_b->text);
}

void print_sentence(const Sentence *sentence) {
    printf("%s\n", sentence->text);
}

int main() {
    FILE *input_file;
    char input_buffer[MAX_SENTENCE_LENGTH];
    Sentence sentences[1000];
    int num_sentences = 0;

    input_file = fopen("input.txt", "r");

    if (input_file == NULL) {
        printf("Error: Could not open input file.\n");
        exit(1);
    }

    while (fgets(input_buffer, MAX_SENTENCE_LENGTH, input_file)!= NULL) {
        if (num_sentences >= 1000) {
            printf("Error: Too many sentences.\n");
            exit(1);
        }

        int length = strlen(input_buffer);
        if (length > MAX_SENTENCE_LENGTH - 1) {
            length = MAX_SENTENCE_LENGTH - 1;
        }

        strncpy(sentences[num_sentences].text, input_buffer, length);
        sentences[num_sentences].length = length;
        num_sentences++;
    }

    fclose(input_file);

    qsort(sentences, num_sentences, sizeof(Sentence), compare_sentences);

    for (int i = 0; i < num_sentences; i++) {
        print_sentence(&sentences[i]);
    }

    return 0;
}