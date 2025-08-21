//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 50

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

int compareWords(const void* a, const void* b) {
    const char* wordA = *(const char**)a;
    const char* wordB = *(const char**)b;
    return strcmp(wordA, wordB);
}

void printWords(WordCount* words, int numWords) {
    qsort(words, numWords, sizeof(WordCount), compareWords);
    for (int i = 0; i < numWords; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }
}

int main() {
    char input[MAX_WORD_LENGTH];
    char word[MAX_WORD_LENGTH];
    WordCount words[MAX_WORDS];
    int numWords = 0;

    printf("Enter some text:\n");
    fgets(input, MAX_WORD_LENGTH, stdin);

    char* token = strtok(input, ",.?!-");
    while (token!= NULL) {
        strcpy(word, token);
        int wordLength = strlen(word);
        if (wordLength > 0 && wordLength <= MAX_WORD_LENGTH) {
            for (int i = 0; i < numWords; i++) {
                if (strcmp(words[i].word, word) == 0) {
                    words[i].count++;
                    break;
                }
            }
            if (numWords >= MAX_WORDS) {
                printf("Too many words!\n");
                exit(1);
            }
            strcpy(words[numWords].word, word);
            words[numWords].count = 1;
            numWords++;
        }
        token = strtok(NULL, ",.?!-");
    }

    printWords(words, numWords);

    return 0;
}