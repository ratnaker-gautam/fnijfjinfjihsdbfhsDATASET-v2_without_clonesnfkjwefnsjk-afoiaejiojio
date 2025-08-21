//Falcon-180B DATASET v1.0 Category: Database Indexing System ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 50

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} Word;

int compareWords(const void *a, const void *b) {
    Word *wordA = (Word *)a;
    Word *wordB = (Word *)b;
    return strcmp(wordA->word, wordB->word);
}

void printWords(Word *words, int numWords) {
    for (int i = 0; i < numWords; i++) {
        printf("%s (%d)\n", words[i].word, words[i].count);
    }
}

int main() {
    char input[MAX_WORD_LENGTH];
    char *token;
    Word words[MAX_WORDS];
    int numWords = 0;
    int wordLength;

    printf("Enter text to be indexed:\n");
    fgets(input, MAX_WORD_LENGTH, stdin);
    input[strcspn(input, "\n")] = '\0'; // remove newline character

    token = strtok(input, ",.?!;:");
    while (token!= NULL) {
        wordLength = strlen(token);
        if (wordLength > MAX_WORD_LENGTH) {
            printf("Error: word '%s' is too long\n", token);
            exit(1);
        }
        strcpy(words[numWords].word, token);
        numWords++;
        if (numWords >= MAX_WORDS) {
            printf("Error: too many words\n");
            exit(1);
        }
        token = strtok(NULL, ",.?!;:");
    }

    qsort(words, numWords, sizeof(Word), compareWords);

    printf("Indexed words:\n");
    printWords(words, numWords);

    return 0;
}