//Falcon-180B DATASET v1.0 Category: Greedy Algorithms ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 20

typedef struct {
    char word[MAX_WORD_LENGTH];
    int length;
} Word;

void getWords(char* input, Word* words, int* numWords) {
    char* token = strtok(input, " ");
    int currWord = 0;
    while (token!= NULL) {
        if (currWord >= MAX_WORDS) {
            printf("Error: Too many words.\n");
            exit(1);
        }
        strcpy(words[currWord].word, token);
        words[currWord].length = strlen(token);
        currWord++;
        token = strtok(NULL, " ");
    }
    *numWords = currWord;
}

bool compareWords(const void* a, const void* b) {
    const Word* wordA = (const Word*)a;
    const Word* wordB = (const Word*)b;
    return strcmp(wordA->word, wordB->word) > 0;
}

void printWords(Word* words, int numWords) {
    qsort(words, numWords, sizeof(Word), compareWords);
    for (int i = 0; i < numWords; i++) {
        printf("%s (%d)\n", words[i].word, words[i].length);
    }
}

int main() {
    char input[MAX_WORD_LENGTH * 2];
    printf("Enter a sentence: ");
    fgets(input, sizeof(input), stdin);
    input[strcspn(input, "\n")] = '\0'; // Remove newline character
    Word words[MAX_WORDS];
    int numWords = 0;
    getWords(input, words, &numWords);
    printWords(words, numWords);
    return 0;
}