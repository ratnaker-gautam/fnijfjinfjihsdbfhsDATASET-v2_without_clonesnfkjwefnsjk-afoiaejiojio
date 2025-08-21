//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: genious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 100000
#define MAX_WORD_LEN 100

typedef struct {
    char word[MAX_WORD_LEN];
    int count;
} WordCount;

void readFile(const char* fileName, WordCount words[MAX_WORDS]) {
    FILE* file = fopen(fileName, "r");
    if (file == NULL) {
        printf("Error: could not open file '%s'\n", fileName);
        exit(1);
    }

    char ch;
    int wordLen = 0;
    int wordCount = 0;

    while ((ch = fgetc(file))!= EOF) {
        if (isalpha(ch)) {
            words[wordCount].word[wordLen++] = tolower(ch);
        } else if (wordLen > 0) {
            words[wordCount].word[wordLen] = '\0';
            words[wordCount++].count = 1;
            wordLen = 0;
        }
    }

    if (wordLen > 0) {
        words[wordCount].word[wordLen] = '\0';
        words[wordCount++].count = 1;
    }

    fclose(file);
}

void printWords(WordCount words[MAX_WORDS], int numWords) {
    printf("Word\tCount\n");
    for (int i = 0; i < numWords; i++) {
        printf("%s\t%d\n", words[i].word, words[i].count);
    }
}

int main(int argc, char** argv) {
    if (argc < 2) {
        printf("Usage: %s <file>\n", argv[0]);
        return 1;
    }

    WordCount words[MAX_WORDS];
    readFile(argv[1], words);

    int numWords = 0;
    for (int i = 0; i < MAX_WORDS; i++) {
        if (words[i].word[0] == '\0') {
            break;
        }
        numWords++;
    }

    printWords(words, numWords);

    return 0;
}