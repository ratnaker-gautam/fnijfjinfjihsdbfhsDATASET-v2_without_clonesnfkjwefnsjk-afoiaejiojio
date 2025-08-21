//Falcon-180B DATASET v1.0 Category: Procedural Space Adventure ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 20

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

void countWords(char *text, WordCount *wordCounts, int numWords) {
    char *token;
    int i = 0;

    while ((token = strtok(text, " \t\n\r\f\v"))!= NULL) {
        if (i >= numWords) {
            break;
        }

        int len = strlen(token);
        if (len > MAX_WORD_LENGTH) {
            len = MAX_WORD_LENGTH;
        }

        strncpy(wordCounts[i].word, token, len);
        wordCounts[i].word[len] = '\0';
        wordCounts[i].count = 1;

        i++;
    }
}

void printWordCounts(WordCount *wordCounts, int numWords) {
    for (int i = 0; i < numWords; i++) {
        if (wordCounts[i].count > 0) {
            printf("%s: %d\n", wordCounts[i].word, wordCounts[i].count);
        }
    }
}

int main() {
    char text[10000];
    WordCount wordCounts[MAX_WORDS];
    int numWords = 0;

    printf("Enter some text:\n");
    fgets(text, sizeof(text), stdin);

    countWords(text, wordCounts, MAX_WORDS);
    printWordCounts(wordCounts, numWords);

    return 0;
}