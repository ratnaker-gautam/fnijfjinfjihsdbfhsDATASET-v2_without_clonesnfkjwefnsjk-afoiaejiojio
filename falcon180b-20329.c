//Falcon-180B DATASET v1.0 Category: Alien Language Translator ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 20

typedef struct {
    char word[MAX_WORD_LENGTH];
    int frequency;
} WordFrequency;

int compareWords(const void* a, const void* b) {
    const WordFrequency* w1 = a;
    const WordFrequency* w2 = b;
    return strcmp(w1->word, w2->word);
}

int main() {
    char inputString[10000];
    char word[MAX_WORD_LENGTH];
    int wordCount = 0;
    WordFrequency words[MAX_WORDS];

    // Read input string
    printf("Enter a string to translate: ");
    fgets(inputString, sizeof(inputString), stdin);
    inputString[strcspn(inputString, "\n")] = '\0';

    // Tokenize input string
    char* token = strtok(inputString, ",.?!;:");
    while (token!= NULL) {
        // Convert word to lowercase
        strcpy(word, token);
        for (int i = 0; i < strlen(word); i++) {
            word[i] = tolower(word[i]);
        }

        // Check if word is already in array
        WordFrequency* foundWord = bsearch(word, words, wordCount, sizeof(WordFrequency), compareWords);
        if (foundWord!= NULL) {
            foundWord->frequency++;
        } else {
            // Add new word to array
            if (wordCount >= MAX_WORDS) {
                printf("Error: Too many unique words.\n");
                exit(1);
            }
            strcpy(words[wordCount].word, word);
            words[wordCount].frequency = 1;
            wordCount++;
        }

        token = strtok(NULL, ",.?!;:");
    }

    // Sort words by frequency
    qsort(words, wordCount, sizeof(WordFrequency), compareWords);

    // Print word frequencies
    printf("Word frequencies:\n");
    for (int i = 0; i < wordCount; i++) {
        printf("%s: %d\n", words[i].word, words[i].frequency);
    }

    // Translate input string
    printf("\nTranslated string:\n");
    token = strtok(inputString, ",.?!;:");
    while (token!= NULL) {
        WordFrequency* foundWord = bsearch(token, words, wordCount, sizeof(WordFrequency), compareWords);
        if (foundWord!= NULL) {
            printf("%s ", foundWord->word);
        } else {
            printf("%s ", token);
        }
        token = strtok(NULL, ",.?!;:");
    }
    printf("\n");

    return 0;
}