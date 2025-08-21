//Falcon-180B DATASET v1.0 Category: Text Summarizer ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_SENTENCE_LENGTH 1000
#define MAX_SENTENCES 1000
#define MIN_SENTENCE_LENGTH 10

typedef struct {
    char *text;
    int length;
} Sentence;

int compare_sentences(const void *a, const void *b) {
    const Sentence *sentence_a = (const Sentence *)a;
    const Sentence *sentence_b = (const Sentence *)b;

    return strcmp(sentence_a->text, sentence_b->text);
}

int main() {
    FILE *input_file = fopen("input.txt", "r");
    if (input_file == NULL) {
        printf("Error: Could not open input file.\n");
        exit(1);
    }

    int num_sentences = 0;
    Sentence sentences[MAX_SENTENCES];

    char line[MAX_SENTENCE_LENGTH];
    while (fgets(line, MAX_SENTENCE_LENGTH, input_file)!= NULL) {
        line[strcspn(line, "\n")] = '\0'; // Remove newline character

        if (strlen(line) >= MIN_SENTENCE_LENGTH) {
            sentences[num_sentences].text = strdup(line);
            sentences[num_sentences].length = strlen(line);
            num_sentences++;
        }
    }

    fclose(input_file);

    qsort(sentences, num_sentences, sizeof(Sentence), compare_sentences);

    printf("Summary:\n");
    for (int i = 0; i < num_sentences; i++) {
        printf("%s\n", sentences[i].text);
    }

    for (int i = 0; i < num_sentences; i++) {
        free(sentences[i].text);
    }

    return 0;
}