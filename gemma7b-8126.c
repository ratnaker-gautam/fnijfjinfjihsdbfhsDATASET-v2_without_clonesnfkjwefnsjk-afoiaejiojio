//Gemma-7B DATASET v1.0 Category: Word Frequency Counter ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 1000

int main() {
    char **words = NULL;
    char text[] = "The quick brown fox jumps over the lazy dog. The quick brown fox jumps over the lazy dog. The quick brown fox jumps over the lazy dog. The quick brown fox jumps over the lazy dog.";

    words = tokenize(text);

    word_frequency(words);

    free(words);

    return 0;
}

void tokenize(char *text) {
    char **words = NULL;
    int i = 0;
    int word_count = 0;

    words = malloc(MAX_WORDS * sizeof(char *));

    for (i = 0; i < strlen(text); i++) {
        if (text[i] == ' ' || text[i] == '\n' || text[i] == '\t') {
            words[word_count++] = malloc(MAX_WORDS * sizeof(char));
            strcpy(words[word_count - 1], text + i - word_count);
        }
    }

    words[word_count] = NULL;

    return words;
}

void word_frequency(char **words) {
    int i = 0;
    int word_frequency[MAX_WORDS] = {0};

    for (i = 0; words[i] != NULL; i++) {
        word_frequency[strcmp(words[i], words[0])]++;
    }

    printf("Word frequency:\n");
    for (i = 0; words[i] != NULL; i++) {
        printf("%s: %d\n", words[i], word_frequency[strcmp(words[i], words[0])]);
    }
}