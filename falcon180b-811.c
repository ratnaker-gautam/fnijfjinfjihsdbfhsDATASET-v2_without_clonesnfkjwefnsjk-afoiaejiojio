//Falcon-180B DATASET v1.0 Category: Ebook reader ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_SIZE 1024
#define MAX_WORD_SIZE 64
#define MAX_WORDS 1000

typedef struct {
    char word[MAX_WORD_SIZE];
    int count;
} Word;

typedef struct {
    Word words[MAX_WORDS];
    int numWords;
    int totalWords;
} WordList;

void initializeWordList(WordList *wordList) {
    memset(wordList, 0, sizeof(WordList));
}

void addWord(WordList *wordList, char *word) {
    int i;
    for (i = 0; i < wordList->numWords; i++) {
        if (strcmp(wordList->words[i].word, word) == 0) {
            wordList->words[i].count++;
            return;
        }
    }
    if (wordList->numWords == MAX_WORDS) {
        printf("Error: Word list is full.\n");
        return;
    }
    strncpy(wordList->words[wordList->numWords].word, word, MAX_WORD_SIZE);
    wordList->words[wordList->numWords].count = 1;
    wordList->numWords++;
    wordList->totalWords++;
}

void printWordList(WordList *wordList) {
    int i;
    for (i = 0; i < wordList->numWords; i++) {
        printf("%s %d\n", wordList->words[i].word, wordList->words[i].count);
    }
}

int main() {
    FILE *file;
    char line[MAX_LINE_SIZE];
    char word[MAX_WORD_SIZE];
    WordList wordList;

    initializeWordList(&wordList);

    file = fopen("example.txt", "r");
    if (file == NULL) {
        printf("Error: Could not open file.\n");
        return 1;
    }

    while (fgets(line, MAX_LINE_SIZE, file)!= NULL) {
        char *token;
        char *delimiter = " \t\r\n\f\v";
        token = strtok(line, delimiter);
        while (token!= NULL) {
            strncpy(word, token, MAX_WORD_SIZE);
            addWord(&wordList, word);
            token = strtok(NULL, delimiter);
        }
    }

    fclose(file);

    printWordList(&wordList);

    return 0;
}