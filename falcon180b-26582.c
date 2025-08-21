//Falcon-180B DATASET v1.0 Category: Alien Language Translator ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 10

typedef struct {
    char *word;
    int count;
} WordCount;

void add_word(char *word, WordCount *word_counts, int num_words) {
    int i;
    for (i = 0; i < num_words; i++) {
        if (strcmp(word_counts[i].word, word) == 0) {
            word_counts[i].count++;
            return;
        }
    }
    if (num_words >= MAX_WORDS) {
        printf("Error: Too many words!\n");
        exit(1);
    }
    word_counts[num_words].word = strdup(word);
    word_counts[num_words].count = 1;
    num_words++;
}

void print_word_counts(WordCount *word_counts, int num_words) {
    int i;
    for (i = 0; i < num_words; i++) {
        printf("%s: %d\n", word_counts[i].word, word_counts[i].count);
    }
}

int main() {
    char input[MAX_WORD_LENGTH];
    char *word;
    WordCount word_counts[MAX_WORDS];
    int num_words = 0;
    int i;

    printf("Enter words to count (type 'done' to finish):\n");
    while (fgets(input, MAX_WORD_LENGTH, stdin)!= NULL) {
        if (strcmp(input, "done") == 0) {
            break;
        }
        word = strtok(input, ",.?!;:");
        while (word!= NULL) {
            add_word(word, word_counts, num_words);
            word = strtok(NULL, ",.?!;:");
        }
    }
    print_word_counts(word_counts, num_words);

    return 0;
}