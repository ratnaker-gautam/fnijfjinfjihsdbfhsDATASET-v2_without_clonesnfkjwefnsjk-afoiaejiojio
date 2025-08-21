//Code Llama-13B DATASET v1.0 Category: Word Frequency Counter ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORD_LENGTH 100
#define MAX_LINE_LENGTH 1024

struct word_freq {
    char word[MAX_WORD_LENGTH];
    int count;
};

int word_count(char *str) {
    int count = 0;
    char *ptr = str;
    while (*ptr != '\0') {
        if (*ptr == ' ' || *ptr == '\n') {
            count++;
        }
        ptr++;
    }
    return count;
}

void word_freq_count(char *str, struct word_freq *freq) {
    char *ptr = str;
    char *word = strtok(str, " ");
    while (word != NULL) {
        if (strlen(word) < MAX_WORD_LENGTH) {
            strcpy(freq->word, word);
            freq->count++;
        }
        word = strtok(NULL, " ");
    }
}

int main(int argc, char **argv) {
    char *str = "This is an example sentence.";
    struct word_freq freq[MAX_WORD_LENGTH];
    int i, j;

    for (i = 0; i < MAX_WORD_LENGTH; i++) {
        freq[i].count = 0;
    }

    word_freq_count(str, freq);

    for (i = 0; i < MAX_WORD_LENGTH; i++) {
        printf("%s: %d\n", freq[i].word, freq[i].count);
    }

    return 0;
}