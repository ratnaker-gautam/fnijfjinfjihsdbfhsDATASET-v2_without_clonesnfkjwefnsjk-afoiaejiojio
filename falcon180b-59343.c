//Falcon-180B DATASET v1.0 Category: Word Frequency Counter ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORD_SIZE 100
#define MAX_NUM_WORDS 10000

typedef struct {
    char word[MAX_WORD_SIZE];
    int count;
} WordCount;

int compareWords(const void *a, const void *b) {
    WordCount *wordA = (WordCount *) a;
    WordCount *wordB = (WordCount *) b;

    return strcmp(wordA->word, wordB->word);
}

int main() {
    char input[1000];
    char word[MAX_WORD_SIZE];
    int numWords = 0;
    WordCount words[MAX_NUM_WORDS];

    printf("Enter text: ");
    fgets(input, 1000, stdin);

    char *token = strtok(input, " \t\n\r\f\v");
    while (token!= NULL) {
        strcpy(word, token);
        int i;
        for (i = 0; i < strlen(word); i++) {
            if (!isalpha(word[i])) {
                word[i] = '\0';
            }
        }
        int found = 0;
        for (i = 0; i < numWords; i++) {
            if (strcmp(words[i].word, word) == 0) {
                words[i].count++;
                found = 1;
                break;
            }
        }
        if (!found) {
            if (numWords >= MAX_NUM_WORDS) {
                printf("Too many unique words.\n");
                exit(1);
            }
            strcpy(words[numWords].word, word);
            words[numWords].count = 1;
            numWords++;
        }
        token = strtok(NULL, " \t\n\r\f\v");
    }

    qsort(words, numWords, sizeof(WordCount), compareWords);

    printf("Word\tFrequency\n");
    for (int i = 0; i < numWords; i++) {
        printf("%s\t%d\n", words[i].word, words[i].count);
    }

    return 0;
}