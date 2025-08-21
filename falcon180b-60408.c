//Falcon-180B DATASET v1.0 Category: Metadata Extractor ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_SIZE 1024
#define MAX_WORD_SIZE 256
#define MAX_WORDS 1000

struct Word {
    char word[MAX_WORD_SIZE];
    int count;
};

struct Word words[MAX_WORDS];
int numWords = 0;

void addWord(char* word) {
    int i;
    for (i = 0; i < numWords; i++) {
        if (strcmp(words[i].word, word) == 0) {
            words[i].count++;
            return;
        }
    }
    if (numWords < MAX_WORDS) {
        strcpy(words[numWords].word, word);
        words[numWords].count = 1;
        numWords++;
    }
}

void printWords() {
    int i;
    for (i = 0; i < numWords; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }
}

int main() {
    FILE* file;
    char line[MAX_LINE_SIZE];
    char word[MAX_WORD_SIZE];
    char* token;
    int i;

    file = fopen("input.txt", "r");
    if (file == NULL) {
        printf("Error opening file\n");
        return 1;
    }

    numWords = 0;
    while (fgets(line, MAX_LINE_SIZE, file)!= NULL) {
        i = 0;
        token = strtok(line, " \t\n\r\f");
        while (token!= NULL) {
            strcpy(word, token);
            addWord(word);
            token = strtok(NULL, " \t\n\r\f");
        }
    }

    printWords();

    fclose(file);
    return 0;
}