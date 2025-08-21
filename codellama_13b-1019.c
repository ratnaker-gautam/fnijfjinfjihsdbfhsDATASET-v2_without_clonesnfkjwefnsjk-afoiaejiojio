//Code Llama-13B DATASET v1.0 Category: Spam Detection System ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 20
#define MAX_WORD_COUNT 100

typedef struct {
    char word[MAX_WORD_LENGTH];
    int frequency;
} Word;

void read_words(Word words[], int *word_count) {
    char line[1024];
    char *token;
    int i = 0;

    while (fgets(line, sizeof(line), stdin) != NULL) {
        token = strtok(line, " \t\n");
        while (token != NULL) {
            strcpy(words[i].word, token);
            words[i].frequency = 1;
            i++;
            token = strtok(NULL, " \t\n");
        }
    }

    *word_count = i;
}

void sort_words(Word words[], int word_count) {
    int i, j;
    Word temp;

    for (i = 1; i < word_count; i++) {
        for (j = 0; j < i; j++) {
            if (strcmp(words[i].word, words[j].word) < 0) {
                temp = words[i];
                words[i] = words[j];
                words[j] = temp;
            }
        }
    }
}

void print_words(Word words[], int word_count) {
    int i;

    for (i = 0; i < word_count; i++) {
        printf("%s\n", words[i].word);
    }
}

int main() {
    Word words[MAX_WORD_COUNT];
    int word_count;

    read_words(words, &word_count);
    sort_words(words, word_count);
    print_words(words, word_count);

    return 0;
}