//Code Llama-13B DATASET v1.0 Category: Word Frequency Counter ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORD_LENGTH 20
#define MAX_WORD_COUNT 100

struct word_frequency {
    char word[MAX_WORD_LENGTH];
    int frequency;
};

void count_word_frequency(char* text, struct word_frequency* word_frequencies) {
    char* token;
    int i = 0;

    token = strtok(text, " ");
    while (token != NULL) {
        int j;
        for (j = 0; j < i; j++) {
            if (strcmp(token, word_frequencies[j].word) == 0) {
                word_frequencies[j].frequency++;
                break;
            }
        }
        if (j == i) {
            strcpy(word_frequencies[i].word, token);
            word_frequencies[i].frequency = 1;
            i++;
        }
        token = strtok(NULL, " ");
    }
}

void print_word_frequency(struct word_frequency* word_frequencies, int count) {
    int i;
    for (i = 0; i < count; i++) {
        printf("%s: %d\n", word_frequencies[i].word, word_frequencies[i].frequency);
    }
}

int main() {
    char text[] = "The quick brown fox jumps over the lazy dog";
    struct word_frequency word_frequencies[MAX_WORD_COUNT];

    count_word_frequency(text, word_frequencies);
    print_word_frequency(word_frequencies, MAX_WORD_COUNT);

    return 0;
}