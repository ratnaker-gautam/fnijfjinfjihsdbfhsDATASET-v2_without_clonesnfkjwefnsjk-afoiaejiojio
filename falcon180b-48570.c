//Falcon-180B DATASET v1.0 Category: Text processing ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 50

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

int compareWords(const void *a, const void *b) {
    WordCount *wordA = (WordCount *)a;
    WordCount *wordB = (WordCount *)b;

    if (wordA->count > wordB->count) {
        return -1;
    } else if (wordA->count < wordB->count) {
        return 1;
    } else {
        return 0;
    }
}

int main() {
    char inputText[1000000];
    char *token;
    int wordCount = 0;
    WordCount wordArray[MAX_WORDS];

    printf("Enter a text:\n");
    fgets(inputText, sizeof(inputText), stdin);

    token = strtok(inputText, ",.?!;:");
    while (token!= NULL) {
        strcpy(wordArray[wordCount].word, token);
        wordArray[wordCount].count = 1;
        wordCount++;

        if (wordCount == MAX_WORDS) {
            break;
        }

        token = strtok(NULL, ",.?!;:");
    }

    qsort(wordArray, wordCount, sizeof(WordCount), compareWords);

    printf("Word count:\n");
    for (int i = 0; i < wordCount; i++) {
        printf("%s: %d\n", wordArray[i].word, wordArray[i].count);
    }

    return 0;
}