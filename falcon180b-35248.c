//Falcon-180B DATASET v1.0 Category: Text processing ; Style: ephemeral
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
    return strcmp(*(char **)a, *(char **)b);
}

void processText(char *text) {
    char *word;
    int wordCount = 0;
    WordCount wordList[MAX_WORDS];

    for (word = strtok(text, " \t\n\r\f\v.,!?;:\"'()[]{}<>"); word!= NULL; word = strtok(NULL, " \t\n\r\f\v.,!?;:\"'()[]{}<>")) {
        if (wordCount >= MAX_WORDS) {
            break;
        }

        if (strlen(word) > MAX_WORD_LENGTH) {
            printf("Error: Word is too long.\n");
            exit(1);
        }

        strcpy(wordList[wordCount].word, word);
        wordList[wordCount].count = 1;
        wordCount++;
    }

    qsort(wordList, wordCount, sizeof(WordCount), compareWords);

    printf("Total words: %d\n", wordCount);

    for (int i = 0; i < wordCount; i++) {
        printf("%s: %d\n", wordList[i].word, wordList[i].count);
    }
}

int main() {
    char text[100000];

    printf("Enter text:\n");
    fgets(text, sizeof(text), stdin);

    processText(text);

    return 0;
}