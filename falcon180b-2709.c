//Falcon-180B DATASET v1.0 Category: Cat Language Translator ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MAX_WORD_LEN 100

typedef struct {
    char word[MAX_WORD_LEN];
    int count;
} WordCount;

int compareWords(const void *a, const void *b) {
    WordCount *wordA = (WordCount *)a;
    WordCount *wordB = (WordCount *)b;

    return strcmp(wordA->word, wordB->word);
}

int main() {
    char input[MAX_WORD_LEN];
    char *token;
    WordCount words[MAX_WORDS];
    int numWords = 0;
    int i;

    printf("Enter a sentence: ");
    fgets(input, MAX_WORD_LEN, stdin);

    // Remove newline character
    input[strcspn(input, "\n")] = '\0';

    // Convert input to lowercase
    for (i = 0; input[i]!= '\0'; i++) {
        input[i] = tolower(input[i]);
    }

    // Tokenize input
    token = strtok(input, " ");
    while (token!= NULL) {
        // Check if we have reached the maximum number of words
        if (numWords == MAX_WORDS) {
            printf("Maximum number of words exceeded.\n");
            break;
        }

        // Check if word is already in the array
        int found = 0;
        for (i = 0; i < numWords; i++) {
            if (strcmp(words[i].word, token) == 0) {
                words[i].count++;
                found = 1;
                break;
            }
        }

        // Add new word to the array
        if (!found) {
            strncpy(words[numWords].word, token, MAX_WORD_LEN);
            words[numWords].count = 1;
            numWords++;
        }

        token = strtok(NULL, " ");
    }

    // Sort words by frequency
    qsort(words, numWords, sizeof(WordCount), compareWords);

    // Print word count
    printf("Word count:\n");
    for (i = 0; i < numWords; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }

    return 0;
}