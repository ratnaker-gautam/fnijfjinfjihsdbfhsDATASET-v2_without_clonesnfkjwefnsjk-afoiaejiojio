//Falcon-180B DATASET v1.0 Category: Greedy Algorithms ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 20

typedef struct {
    char *word;
    int length;
} Word;

int compareWords(const void *a, const void *b) {
    const Word *wordA = a;
    const Word *wordB = b;
    return strcmp(wordA->word, wordB->word);
}

int main() {
    char input[MAX_WORD_LENGTH];
    char *wordList[MAX_WORDS];
    int numWords = 0;
    int i, j, k;
    char *word;
    char *delimiter = ",.?!;:\"'()[]{}<>";
    bool firstWord = true;
    int maxWordLength = 0;

    printf("Enter a sentence or phrase: ");
    fgets(input, MAX_WORD_LENGTH, stdin);
    input[strcspn(input, "\n")] = '\0';

    // Remove punctuation marks
    for (i = 0; i < strlen(input); i++) {
        if (!strchr(delimiter, tolower(input[i]))) {
            input[i] = tolower(input[i]);
        }
    }

    // Tokenize the input
    word = strtok(input, delimiter);
    while (word!= NULL) {
        if (numWords >= MAX_WORDS) {
            printf("Error: Too many words.\n");
            exit(1);
        }
        if (strlen(word) > MAX_WORD_LENGTH) {
            printf("Error: Word is too long.\n");
            exit(1);
        }
        if (firstWord) {
            strcpy(wordList[numWords], word);
            firstWord = false;
        } else {
            strcat(wordList[numWords], " ");
            strcat(wordList[numWords], word);
        }
        if (strlen(wordList[numWords]) > maxWordLength) {
            maxWordLength = strlen(wordList[numWords]);
        }
        numWords++;
        word = strtok(NULL, delimiter);
    }

    // Sort the words by length
    qsort(wordList, numWords, sizeof(char *), compareWords);

    // Print the sorted words
    printf("Sorted words by length:\n");
    for (i = 0; i < numWords; i++) {
        printf("%s (%d characters)\n", wordList[i], strlen(wordList[i]));
    }

    return 0;
}