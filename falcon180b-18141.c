//Falcon-180B DATASET v1.0 Category: Word Frequency Counter ; Style: medieval
#include <stdio.h>
#include <ctype.h>
#include <string.h>
#include <stdlib.h>
#include <stdbool.h>

#define MAX_WORD_LENGTH 100
#define MAX_WORD_COUNT 100

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

bool is_alpha(char c) {
    return isalpha(tolower(c));
}

void remove_punctuation(char* str) {
    int i = 0;
    while (str[i]!= '\0') {
        if (!is_alpha(str[i])) {
            str[i] = '\0';
        }
        i++;
    }
}

void split_string(char* str, WordCount* word_counts, int count) {
    char* word = strtok(str, " ");
    while (word!= NULL) {
        remove_punctuation(word);
        for (int i = 0; i < count; i++) {
            if (strcmp(word, word_counts[i].word) == 0) {
                word_counts[i].count++;
                break;
            }
        }
        if (count == MAX_WORD_COUNT) {
            break;
        }
        WordCount new_word_count = {.word = word,.count = 1 };
        word_counts[count++] = new_word_count;
        word = strtok(NULL, " ");
    }
}

void print_word_counts(WordCount* word_counts, int count) {
    for (int i = 0; i < count; i++) {
        printf("%s: %d\n", word_counts[i].word, word_counts[i].count);
    }
}

int main() {
    char input[1000];
    WordCount word_counts[MAX_WORD_COUNT] = { {.word = "",.count = 0 } };
    int count = 0;

    printf("Enter thy text to analyze: ");
    fgets(input, 1000, stdin);

    split_string(input, word_counts, count);

    printf("Word frequency analysis:\n");
    print_word_counts(word_counts, count);

    return 0;
}