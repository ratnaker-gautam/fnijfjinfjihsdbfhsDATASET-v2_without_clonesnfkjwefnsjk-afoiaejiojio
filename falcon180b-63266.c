//Falcon-180B DATASET v1.0 Category: Text processing ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>
#include <locale.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 50

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

void initialize_word_counts(WordCount* word_counts) {
    for (int i = 0; i < MAX_WORDS; i++) {
        word_counts[i].count = 0;
    }
}

void count_words(char* text, WordCount* word_counts) {
    int word_index = 0;
    char* word = strtok(text, " ");
    while (word!= NULL) {
        if (word_index >= MAX_WORDS) {
            break;
        }
        strcpy(word_counts[word_index].word, word);
        word_counts[word_index].count++;
        word_index++;
        word = strtok(NULL, " ");
    }
}

void print_word_counts(WordCount* word_counts) {
    for (int i = 0; i < MAX_WORDS; i++) {
        if (word_counts[i].count > 0) {
            printf("%s: %d\n", word_counts[i].word, word_counts[i].count);
        }
    }
}

int main() {
    setlocale(LC_ALL, "");
    char text[MAX_WORD_LENGTH * 100];
    printf("Enter a block of text: ");
    fgets(text, sizeof(text), stdin);
    text[strcspn(text, "\n")] = '\0'; // remove newline character
    WordCount word_counts[MAX_WORDS];
    initialize_word_counts(word_counts);
    count_words(text, word_counts);
    printf("Word counts:\n");
    print_word_counts(word_counts);
    return 0;
}