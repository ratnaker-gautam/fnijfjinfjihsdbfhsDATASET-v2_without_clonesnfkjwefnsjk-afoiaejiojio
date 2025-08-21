//Code Llama-13B DATASET v1.0 Category: Audio processing ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <ctype.h>
#include <math.h>
#include <time.h>

#define MAX_LINE_LEN 1024
#define MAX_NUM_WORDS 1024

typedef struct {
    char *word;
    int count;
} word_t;

void count_words(char *line, word_t *words, int *num_words) {
    char *token = strtok(line, " ");
    while (token != NULL) {
        int i;
        for (i = 0; i < *num_words; i++) {
            if (strcmp(token, words[i].word) == 0) {
                words[i].count++;
                break;
            }
        }
        if (i == *num_words) {
            words[*num_words].word = strdup(token);
            words[*num_words].count = 1;
            (*num_words)++;
        }
        token = strtok(NULL, " ");
    }
}

void print_words(word_t *words, int num_words) {
    int i;
    for (i = 0; i < num_words; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }
}

int main(int argc, char **argv) {
    char line[MAX_LINE_LEN];
    word_t words[MAX_NUM_WORDS];
    int num_words = 0;

    while (fgets(line, sizeof(line), stdin) != NULL) {
        count_words(line, words, &num_words);
    }

    print_words(words, num_words);

    return 0;
}