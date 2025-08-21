//Falcon-180B DATASET v1.0 Category: Alien Language Translator ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 100

typedef struct {
    char word[MAX_WORD_LENGTH];
    int frequency;
} WordFrequency;

int compareWords(const void *a, const void *b) {
    WordFrequency *wordA = (WordFrequency *)a;
    WordFrequency *wordB = (WordFrequency *)b;

    if (wordA->frequency > wordB->frequency) {
        return -1;
    } else if (wordA->frequency < wordB->frequency) {
        return 1;
    } else {
        return 0;
    }
}

int main() {
    char input[MAX_WORD_LENGTH];
    char *word;
    int numWords = 0;
    WordFrequency words[MAX_WORDS];

    printf("Enter text to analyze:\n");
    fgets(input, MAX_WORD_LENGTH, stdin);

    // Remove trailing newline character
    input[strcspn(input, "\n")] = '\0';

    // Tokenize input text
    word = strtok(input, ",.?!;:");
    while (word!= NULL) {
        if (numWords >= MAX_WORDS) {
            printf("Error: Too many words.\n");
            exit(1);
        }

        // Convert word to lowercase
        strcpy(words[numWords].word, word);
        for (int i = 0; i < strlen(words[numWords].word); i++) {
            words[numWords].word[i] = tolower(words[numWords].word[i]);
        }

        words[numWords].frequency = 1;
        numWords++;

        word = strtok(NULL, ",.?!;:");
    }

    // Sort words by frequency
    qsort(words, numWords, sizeof(WordFrequency), compareWords);

    // Print word frequency table
    printf("Word\tFrequency\n");
    for (int i = 0; i < numWords; i++) {
        printf("%s\t%d\n", words[i].word, words[i].frequency);
    }

    return 0;
}