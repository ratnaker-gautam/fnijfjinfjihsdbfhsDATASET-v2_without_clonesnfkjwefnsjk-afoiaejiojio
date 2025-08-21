//Falcon-180B DATASET v1.0 Category: Alien Language Translator ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 20
#define MAX_SENTENCE_LENGTH 100

typedef struct {
    char *word;
    int count;
} WordFrequency;

int compareWords(const void *a, const void *b) {
    return strcmp(*(char **)a, *(char **)b);
}

int main() {
    char sentence[MAX_SENTENCE_LENGTH];
    char word[MAX_WORD_LENGTH];
    char *words[MAX_WORDS];
    int numWords = 0;
    int i;

    printf("Enter a sentence in English: ");
    fgets(sentence, MAX_SENTENCE_LENGTH, stdin);

    // Remove newline character from end of sentence
    sentence[strcspn(sentence, "\n")] = '\0';

    // Tokenize sentence into words
    char *token = strtok(sentence, " ");
    while (token!= NULL) {
        words[numWords] = token;
        numWords++;
        if (numWords >= MAX_WORDS) {
            printf("Sentence is too long.\n");
            return 1;
        }
        token = strtok(NULL, " ");
    }

    // Count frequency of each word
    WordFrequency frequencies[MAX_WORDS];
    for (i = 0; i < numWords; i++) {
        frequencies[i].word = words[i];
        frequencies[i].count = 1;
    }

    // Sort words by frequency
    qsort(frequencies, numWords, sizeof(WordFrequency), compareWords);

    // Print translation in Alien language
    for (i = 0; i < numWords; i++) {
        printf("%s ", frequencies[i].word);
    }

    return 0;
}