//Falcon-180B DATASET v1.0 Category: Ebook reader ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS_IN_LINE 1000
#define MAX_LINES 10000
#define MAX_WORD_LENGTH 50

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

void addWord(char* word, WordCount* wordCounts, int numWords) {
    int i;
    for (i = 0; i < numWords; i++) {
        if (strcmp(wordCounts[i].word, word) == 0) {
            wordCounts[i].count++;
            return;
        }
    }
    strcpy(wordCounts[numWords].word, word);
    wordCounts[numWords].count = 1;
    numWords++;
}

void printWordCounts(WordCount* wordCounts, int numWords) {
    int i;
    for (i = 0; i < numWords; i++) {
        printf("%s: %d\n", wordCounts[i].word, wordCounts[i].count);
    }
}

int main() {
    FILE* file;
    char line[MAX_WORDS_IN_LINE];
    char* word;
    WordCount wordCounts[MAX_LINES];
    int numWords = 0;

    file = fopen("example.txt", "r");
    if (file == NULL) {
        printf("Error: could not open file.\n");
        return 1;
    }

    while (fgets(line, MAX_WORDS_IN_LINE, file)!= NULL) {
        char* token = strtok(line, ",.!?;:");
        while (token!= NULL) {
            word = strtok(token, ",.!?;:");
            addWord(word, wordCounts, numWords);
            token = strtok(NULL, ",.!?;:");
        }
    }

    printWordCounts(wordCounts, numWords);

    fclose(file);
    return 0;
}