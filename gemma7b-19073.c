//Gemma-7B DATASET v1.0 Category: Word Frequency Counter ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 1000

typedef struct Word {
    char *word;
    int frequency;
} Word;

void countWords(char *text) {
    Word words[MAX_WORDS];
    int i = 0, wordCount = 0;

    // Tokenize the text
    char *token = strtok(text, " ");

    // Allocate memory for each word
    while (token) {
        words[wordCount].word = malloc(strlen(token) + 1);
        strcpy(words[wordCount].word, token);
        words[wordCount].frequency = 1;
        wordCount++;
        token = strtok(NULL, " ");
    }

    // Count word frequency
    for (i = 0; i < wordCount; i++) {
        int j = i + 1;
        for (j = i + 1; j < wordCount; j++) {
            if (strcmp(words[i].word, words[j].word) == 0) {
                words[i].frequency++;
            }
        }
    }

    // Print word frequency
    for (i = 0; i < wordCount; i++) {
        printf("%s: %d\n", words[i].word, words[i].frequency);
    }
}

int main() {
    char *text = "This is a sample text with many words. The words are repeated several times. Some words are unique, while others are not.";

    countWords(text);

    return 0;
}