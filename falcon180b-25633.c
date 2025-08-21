//Falcon-180B DATASET v1.0 Category: Text processing ; Style: curious
#include <stdio.h>
#include <ctype.h>
#include <string.h>
#include <stdlib.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 50

struct word_count {
    char word[MAX_WORD_LENGTH];
    int count;
};

int compare_words(const void *a, const void *b) {
    struct word_count *word1 = (struct word_count *)a;
    struct word_count *word2 = (struct word_count *)b;

    return strcmp(word1->word, word2->word);
}

void count_words(char *text, struct word_count *word_counts, int num_words) {
    char *token;
    int i = 0;

    token = strtok(text, ",.!?;:");
    while (token!= NULL && i < num_words) {
        strcpy(word_counts[i].word, token);
        word_counts[i].count = 1;
        i++;
        token = strtok(NULL, ",.!?;:");
    }
}

void print_word_counts(struct word_count *word_counts, int num_words) {
    qsort(word_counts, num_words, sizeof(struct word_count), compare_words);

    for (int i = 0; i < num_words; i++) {
        if (word_counts[i].count > 0) {
            printf("%s: %d\n", word_counts[i].word, word_counts[i].count);
        }
    }
}

int main() {
    char text[MAX_WORDS * MAX_WORD_LENGTH];
    char word[MAX_WORD_LENGTH];
    int num_words = 0;

    printf("Enter some text: ");
    fgets(text, sizeof(text), stdin);

    struct word_count word_counts[MAX_WORDS];

    count_words(text, word_counts, MAX_WORDS);
    print_word_counts(word_counts, num_words);

    return 0;
}