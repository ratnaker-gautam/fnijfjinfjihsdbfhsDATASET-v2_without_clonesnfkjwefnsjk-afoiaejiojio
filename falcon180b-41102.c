//Falcon-180B DATASET v1.0 Category: Word Frequency Counter ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORD_LENGTH 100
#define MAX_WORD_COUNT 10000

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

void countWords(char* text, int start, int end, WordCount words[MAX_WORD_COUNT]) {
    if (start >= end) {
        return;
    }

    char* wordStart = text + start;
    while (isspace(wordStart[0])) {
        wordStart++;
    }

    char* wordEnd = wordStart;
    while (!isspace(wordEnd[0]) && wordEnd < text + end) {
        wordEnd++;
    }

    int wordLength = wordEnd - wordStart;
    if (wordLength > 0 && wordLength <= MAX_WORD_LENGTH) {
        strncpy(words[0].word, wordStart, wordLength);
        words[0].word[wordLength] = '\0';
        words[0].count++;
    }

    countWords(text, start + wordLength, end, words);
}

int main() {
    char text[1000000];
    printf("Enter some text:\n");
    fgets(text, sizeof(text), stdin);

    WordCount words[MAX_WORD_COUNT];
    memset(words, 0, sizeof(words));

    countWords(text, 0, strlen(text) - 1, words);

    printf("Word frequency count:\n");
    for (int i = 0; i < MAX_WORD_COUNT && words[i].count > 0; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }

    return 0;
}