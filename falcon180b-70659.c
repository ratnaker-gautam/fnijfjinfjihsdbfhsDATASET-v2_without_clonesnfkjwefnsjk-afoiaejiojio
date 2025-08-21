//Falcon-180B DATASET v1.0 Category: Searching algorithm ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <ctype.h>
#include <string.h>

#define MAX_WORD_LENGTH 100
#define MAX_SENTENCE_LENGTH 1000

typedef struct {
    char *word;
    int count;
} WordCount;

void initialize_word_count_table(WordCount *table) {
    for (int i = 0; i < 26; i++) {
        table[i].word = (char *) malloc(MAX_WORD_LENGTH * sizeof(char));
        table[i].count = 0;
    }
}

void destroy_word_count_table(WordCount *table) {
    for (int i = 0; i < 26; i++) {
        free(table[i].word);
    }
}

int compare_words(const void *a, const void *b) {
    WordCount *word1 = (WordCount *) a;
    WordCount *word2 = (WordCount *) b;
    return strcmp(word1->word, word2->word);
}

void count_words(char *sentence, WordCount *table) {
    char *word = strtok(sentence, " ");
    while (word!= NULL) {
        int index = tolower(word[0]) - 'a';
        table[index].count++;
        word = strtok(NULL, " ");
    }
}

void print_word_counts(WordCount *table) {
    qsort(table, 26, sizeof(WordCount), compare_words);
    for (int i = 0; i < 26; i++) {
        printf("%c: %s (%d)\n", i + 'a', table[i].word, table[i].count);
    }
}

int main() {
    char sentence[MAX_SENTENCE_LENGTH];
    printf("Enter a sentence: ");
    fgets(sentence, MAX_SENTENCE_LENGTH, stdin);
    sentence[strcspn(sentence, "\n")] = '\0';

    WordCount table[26];
    initialize_word_count_table(table);
    count_words(sentence, table);
    print_word_counts(table);

    destroy_word_count_table(table);
    return 0;
}