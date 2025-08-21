//Falcon-180B DATASET v1.0 Category: Word Frequency Counter ; Style: imaginative
#include <stdio.h>
#include <ctype.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_WORDS 100000
#define MAX_WORD_LENGTH 20

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordFrequency;

WordFrequency words[MAX_WORDS];
int numWords;

bool isWord(char c) {
    return isalpha(c);
}

void readFile(FILE* file) {
    char ch;
    int i = 0;
    while ((ch = fgetc(file))!= EOF) {
        if (isWord(ch)) {
            words[i].word[0] = tolower(ch);
            words[i].count = 1;
            i++;
        }
    }
    numWords = i;
}

void countWords() {
    for (int i = 0; i < numWords - 1; i++) {
        for (int j = i + 1; j < numWords; j++) {
            if (strcmp(words[i].word, words[j].word) == 0) {
                words[i].count += words[j].count;
                words[j].count = 0;
            }
        }
    }
}

void printWords() {
    for (int i = 0; i < numWords; i++) {
        if (words[i].count > 0) {
            printf("%s: %d\n", words[i].word, words[i].count);
        }
    }
}

int main(int argc, char* argv[]) {
    FILE* file;
    file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error: could not open file.\n");
        return 1;
    }
    readFile(file);
    countWords();
    printWords();
    fclose(file);
    return 0;
}