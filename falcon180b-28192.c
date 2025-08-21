//Falcon-180B DATASET v1.0 Category: Performance-Critical Component ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LEN 100
#define MAX_NUM_WORDS 1000

typedef struct {
    char word[MAX_WORD_LEN];
    int count;
} WordCount;

int compareWords(const void *a, const void *b) {
    WordCount *word1 = (WordCount *)a;
    WordCount *word2 = (WordCount *)b;

    if (word1->count > word2->count) {
        return -1;
    } else if (word1->count < word2->count) {
        return 1;
    } else {
        return 0;
    }
}

int main() {
    char input[MAX_WORD_LEN];
    char *word;
    char *token;
    WordCount words[MAX_NUM_WORDS];
    int numWords = 0;

    printf("Enter a string: ");
    fgets(input, MAX_WORD_LEN, stdin);

    // Remove newline character from input
    input[strcspn(input, "\n")] = '\0';

    // Convert input to lowercase
    for (int i = 0; i < strlen(input); i++) {
        input[i] = tolower(input[i]);
    }

    // Tokenize input into words
    token = strtok(input, " ");
    while (token!= NULL) {
        if (numWords == MAX_NUM_WORDS) {
            printf("Error: Too many words in input.\n");
            exit(1);
        }

        strcpy(words[numWords].word, token);
        words[numWords].count = 1;
        numWords++;

        token = strtok(NULL, " ");
    }

    qsort(words, numWords, sizeof(WordCount), compareWords);

    printf("Word count:\n");
    for (int i = 0; i < numWords; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }

    return 0;
}