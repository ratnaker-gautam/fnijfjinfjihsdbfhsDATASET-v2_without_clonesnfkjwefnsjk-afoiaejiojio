//Falcon-180B DATASET v1.0 Category: Text processing ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_WORD_LENGTH 100
#define MAX_SENTENCE_LENGTH 1000

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

int compare_strings(const void *a, const void *b) {
    return strcmp(*(char **)a, *(char **)b);
}

void print_word_counts(WordCount *word_counts, int num_words) {
    qsort(word_counts, num_words, sizeof(WordCount), compare_strings);

    for (int i = 0; i < num_words; i++) {
        printf("%s: %d\n", word_counts[i].word, word_counts[i].count);
    }
}

int main() {
    char input_text[MAX_SENTENCE_LENGTH];
    printf("Enter a sentence: ");
    fgets(input_text, MAX_SENTENCE_LENGTH, stdin);

    char *token = strtok(input_text, " ");
    WordCount word_counts[MAX_WORD_LENGTH];
    int num_words = 0;

    while (token!= NULL) {
        if (num_words >= MAX_WORD_LENGTH) {
            printf("Error: Too many words in sentence.\n");
            exit(1);
        }

        strcpy(word_counts[num_words].word, token);
        word_counts[num_words].count = 1;
        num_words++;

        token = strtok(NULL, " ");
    }

    print_word_counts(word_counts, num_words);

    return 0;
}