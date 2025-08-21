//Falcon-180B DATASET v1.0 Category: Performance-Critical Component ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>

#define MAX_WORD_LENGTH 100
#define MAX_NUM_WORDS 100

typedef struct {
    char *word;
    int length;
} Word;

Word words[MAX_NUM_WORDS];
int numWords;

int isValidWord(char *word) {
    int length = strlen(word);
    if (length > MAX_WORD_LENGTH) {
        return 0;
    }
    for (int i = 0; i < length; i++) {
        if (!isalpha(word[i])) {
            return 0;
        }
    }
    return 1;
}

int compareWords(const void *a, const void *b) {
    Word *wordA = (Word *)a;
    Word *wordB = (Word *)b;
    return strcmp(wordA->word, wordB->word);
}

int main() {
    char input[MAX_WORD_LENGTH];
    while (fgets(input, MAX_WORD_LENGTH, stdin)!= NULL) {
        if (numWords >= MAX_NUM_WORDS) {
            printf("Error: Maximum number of words reached.\n");
            exit(1);
        }
        char *word = strtok(input, ",.?!\n");
        while (word!= NULL) {
            if (isValidWord(word)) {
                if (numWords >= MAX_NUM_WORDS) {
                    printf("Error: Maximum number of words reached.\n");
                    exit(1);
                }
                words[numWords].word = strdup(word);
                words[numWords].length = strlen(word);
                numWords++;
            }
            word = strtok(NULL, ",.?!\n");
        }
    }
    qsort(words, numWords, sizeof(Word), compareWords);
    for (int i = 0; i < numWords; i++) {
        printf("%s (%d)\n", words[i].word, words[i].length);
    }
    return 0;
}