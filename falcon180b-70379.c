//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: medieval
#include <stdio.h>
#include <ctype.h>
#include <string.h>

#define MAX_WORDS 100
#define MAX_WORD_LENGTH 20

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

void countWords(char* text, WordCount* wordCounts) {
    char* wordStart = text;
    char* wordEnd;
    int i = 0;

    while ((wordEnd = strpbrk(wordStart, " \t\n\r\f\v.,?!;:\"'"))!= NULL) {
        if (strlen(wordStart) > 0) {
            strncpy(wordCounts[i].word, wordStart, MAX_WORD_LENGTH);
            wordCounts[i].count++;
            i++;
        }
        wordStart = wordEnd + 1;
    }

    if (strlen(wordStart) > 0) {
        strncpy(wordCounts[i].word, wordStart, MAX_WORD_LENGTH);
        wordCounts[i].count++;
        i++;
    }
}

void printWordCounts(WordCount* wordCounts, int numWords) {
    for (int i = 0; i < numWords; i++) {
        if (wordCounts[i].count > 0) {
            printf("%s: %d\n", wordCounts[i].word, wordCounts[i].count);
        }
    }
}

int main() {
    char text[1000];
    printf("Enter thy text to count words:\n");
    fgets(text, 1000, stdin);

    WordCount wordCounts[MAX_WORDS];
    countWords(text, wordCounts);

    int numWords = 0;
    for (int i = 0; i < MAX_WORDS; i++) {
        if (wordCounts[i].count > 0) {
            numWords++;
        }
    }

    printf("Thy text containeth %d unique words:\n", numWords);
    printWordCounts(wordCounts, numWords);

    return 0;
}