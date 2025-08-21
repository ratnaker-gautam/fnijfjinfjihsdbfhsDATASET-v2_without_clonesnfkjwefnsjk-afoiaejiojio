//Falcon-180B DATASET v1.0 Category: Alien Language Translator ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 20

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordFrequency;

int compareWords(const void *a, const void *b) {
    WordFrequency *wordA = (WordFrequency *) a;
    WordFrequency *wordB = (WordFrequency *) b;

    return strcmp(wordA->word, wordB->word);
}

int main() {
    char inputText[1000000];
    char *token;
    int wordCount = 0;
    WordFrequency words[MAX_WORDS];

    printf("Enter some text to analyze: ");
    fgets(inputText, sizeof(inputText), stdin);

    token = strtok(inputText, ",.:;!?()[]{}\"'");
    while (token!= NULL) {
        if (wordCount >= MAX_WORDS) {
            printf("Error: Too many words.\n");
            exit(1);
        }

        strcpy(words[wordCount].word, token);
        words[wordCount].count = 1;

        wordCount++;
        token = strtok(NULL, ",.:;!?()[]{}\"'");
    }

    // Sort the words alphabetically
    qsort(words, wordCount, sizeof(WordFrequency), compareWords);

    // Print the word frequencies
    printf("Word frequencies:\n");
    for (int i = 0; i < wordCount; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }

    return 0;
}