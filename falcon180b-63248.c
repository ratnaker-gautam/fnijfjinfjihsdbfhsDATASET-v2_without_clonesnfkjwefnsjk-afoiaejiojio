//Falcon-180B DATASET v1.0 Category: Text processing ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 50

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

int compare_words(const void *a, const void *b) {
    const WordCount *wc1 = a;
    const WordCount *wc2 = b;
    return strcmp(wc1->word, wc2->word);
}

void print_word_counts(WordCount *word_counts, int num_words) {
    qsort(word_counts, num_words, sizeof(WordCount), compare_words);
    for (int i = 0; i < num_words; i++) {
        printf("%s: %d\n", word_counts[i].word, word_counts[i].count);
    }
}

int main() {
    char input_text[1000000];
    printf("Enter some text: ");
    fgets(input_text, sizeof(input_text), stdin);

    char *token;
    WordCount word_counts[MAX_WORDS];
    int num_words = 0;

    token = strtok(input_text, ",.!?;:\"'");
    while (token!= NULL) {
        if (num_words >= MAX_WORDS) {
            printf("Too many words! Ignoring the rest.\n");
            break;
        }

        int word_length = strlen(token);
        if (word_length > MAX_WORD_LENGTH) {
            printf("Word '%s' is too long! Ignoring it.\n", token);
            continue;
        }

        strcpy(word_counts[num_words].word, token);
        word_counts[num_words].count = 1;
        num_words++;

        token = strtok(NULL, ",.!?;:\"'");
    }

    print_word_counts(word_counts, num_words);

    return 0;
}