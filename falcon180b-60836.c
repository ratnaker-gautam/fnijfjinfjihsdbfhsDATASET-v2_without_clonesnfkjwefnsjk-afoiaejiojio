//Falcon-180B DATASET v1.0 Category: Bitwise operations ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 100
#define MAX_SENTENCE_LENGTH 1000
#define MAX_WORDS_IN_SENTENCE 100

typedef struct {
    char *word;
    int count;
} WordCount;

int compare(const void *a, const void *b) {
    return (*(char **)a - *(char **)b);
}

void print_word_counts(WordCount *word_counts, int num_words) {
    qsort(word_counts, num_words, sizeof(WordCount), compare);
    for (int i = 0; i < num_words; i++) {
        printf("%s: %d\n", word_counts[i].word, word_counts[i].count);
    }
}

int main() {
    char text[MAX_SENTENCE_LENGTH];
    printf("Enter a medieval text: ");
    fgets(text, MAX_SENTENCE_LENGTH, stdin);
    text[strcspn(text, "\n")] = '\0';

    char *words[MAX_WORDS_IN_SENTENCE];
    int num_words = 0;
    char *token = strtok(text, ",.?!;:\"'");
    while (token!= NULL) {
        if (num_words >= MAX_WORDS_IN_SENTENCE) {
            printf("Error: Too many words in the sentence.\n");
            exit(1);
        }
        if (strlen(token) > MAX_WORD_LENGTH) {
            printf("Error: Word is too long.\n");
            exit(1);
        }
        words[num_words++] = token;
        token = strtok(NULL, ",.?!;:\"'");
    }

    WordCount *word_counts = malloc(num_words * sizeof(WordCount));
    for (int i = 0; i < num_words; i++) {
        word_counts[i].word = words[i];
        word_counts[i].count = 1;
    }

    for (int i = 0; i < num_words - 1; i++) {
        for (int j = i + 1; j < num_words; j++) {
            if (strcmp(word_counts[i].word, word_counts[j].word) == 0) {
                word_counts[i].count++;
                word_counts[j].count = 0;
            }
        }
    }

    print_word_counts(word_counts, num_words);

    free(word_counts);
    for (int i = 0; i < num_words; i++) {
        free(words[i]);
    }

    return 0;
}