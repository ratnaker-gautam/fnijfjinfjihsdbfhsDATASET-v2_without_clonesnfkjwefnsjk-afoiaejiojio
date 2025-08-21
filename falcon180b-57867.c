//Falcon-180B DATASET v1.0 Category: Text Summarizer ; Style: high level of detail
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

#define MAX_SENTENCE_LENGTH 1000
#define MAX_SENTENCES 1000
#define MIN_SENTENCE_LENGTH 5

typedef struct {
    char sentence[MAX_SENTENCE_LENGTH];
    int length;
} sentence_t;

void remove_punctuation(char *sentence) {
    int i, j;
    for (i = 0, j = 0; sentence[i]!= '\0'; i++) {
        if (!isspace(sentence[i]) &&!ispunct(sentence[i])) {
            sentence[j++] = tolower(sentence[i]);
        }
    }
    sentence[j] = '\0';
}

int compare_sentences(const void *a, const void *b) {
    const sentence_t *sentence_a = (const sentence_t *)a;
    const sentence_t *sentence_b = (const sentence_t *)b;

    return strcmp(sentence_a->sentence, sentence_b->sentence);
}

int main() {
    FILE *input_file;
    char input_buffer[MAX_SENTENCE_LENGTH];
    sentence_t sentences[MAX_SENTENCES];
    int num_sentences = 0;

    input_file = fopen("input.txt", "r");

    if (input_file == NULL) {
        printf("Error: could not open input file.\n");
        return 1;
    }

    while (fgets(input_buffer, MAX_SENTENCE_LENGTH, input_file)!= NULL) {
        if (strlen(input_buffer) >= MIN_SENTENCE_LENGTH) {
            remove_punctuation(input_buffer);
            strcpy(sentences[num_sentences].sentence, input_buffer);
            sentences[num_sentences].length = strlen(input_buffer);
            num_sentences++;
        }
    }

    fclose(input_file);

    qsort(sentences, num_sentences, sizeof(sentence_t), compare_sentences);

    for (int i = 0; i < num_sentences; i++) {
        printf("%s\n", sentences[i].sentence);
    }

    return 0;
}