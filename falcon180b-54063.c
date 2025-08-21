//Falcon-180B DATASET v1.0 Category: Text processing ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_LINE_LENGTH 1000
#define MAX_WORD_LENGTH 50

typedef struct {
    char *word;
    int count;
} WordCount;

void word_count(char *text, WordCount *word_counts, int word_counts_size) {
    char *new_text = strtok(text, ",.?!;:");
    while (new_text!= NULL) {
        int i;
        for (i = 0; i < word_counts_size; i++) {
            if (strcmp(new_text, word_counts[i].word) == 0) {
                word_counts[i].count++;
                break;
            }
        }
        if (i == word_counts_size) {
            word_counts[i].word = strdup(new_text);
            word_counts[i].count = 1;
            word_counts_size++;
        }
        new_text = strtok(NULL, ",.?!;:");
    }
}

void print_word_counts(WordCount *word_counts, int word_counts_size) {
    printf("Word\t\tCount\n");
    for (int i = 0; i < word_counts_size; i++) {
        printf("%s\t\t%d\n", word_counts[i].word, word_counts[i].count);
    }
}

int main() {
    char text[MAX_LINE_LENGTH];
    WordCount word_counts[MAX_WORD_LENGTH];
    int word_counts_size = 0;

    printf("Enter a text: ");
    fgets(text, MAX_LINE_LENGTH, stdin);
    text[strcspn(text, "\n")] = '\0';

    word_count(text, word_counts, word_counts_size);
    print_word_counts(word_counts, word_counts_size);

    return 0;
}