//Falcon-180B DATASET v1.0 Category: Database Indexing System ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_WORDS 10000
#define MAX_WORD_LENGTH 100

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

WordCount words[MAX_WORDS];
int numWords = 0;

bool isAlpha(char c) {
    return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z');
}

void addWord(char *word) {
    if (numWords >= MAX_WORDS) {
        printf("Error: Maximum number of words exceeded.\n");
        exit(1);
    }

    int i;
    for (i = 0; i < numWords; i++) {
        if (strcmp(word, words[i].word) == 0) {
            words[i].count++;
            return;
        }
    }

    strcpy(words[numWords].word, word);
    words[numWords].count = 1;
    numWords++;
}

void printWords(int minCount) {
    printf("Words with count greater than or equal to %d:\n", minCount);
    for (int i = 0; i < numWords; i++) {
        if (words[i].count >= minCount) {
            printf("%s %d\n", words[i].word, words[i].count);
        }
    }
}

int main() {
    char input[MAX_WORD_LENGTH];

    while (fgets(input, MAX_WORD_LENGTH, stdin)!= NULL) {
        char *word = strtok(input, " \t\n\r\f\v");

        while (word!= NULL) {
            if (isAlpha(word[0])) {
                addWord(word);
            }

            word = strtok(NULL, " \t\n\r\f\v");
        }
    }

    int minCount;
    printf("Enter minimum word count: ");
    scanf("%d", &minCount);

    printWords(minCount);

    return 0;
}