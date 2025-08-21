//Falcon-180B DATASET v1.0 Category: Word Frequency Counter ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>
#include <stdbool.h>

#define MAX_WORDS 10000
#define MAX_WORD_LENGTH 100

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordFrequency;

WordFrequency words[MAX_WORDS];
int numWords = 0;

bool isValidWord(char *word) {
    int i = 0;
    while (word[i]!= '\0') {
        if (!isalpha(word[i])) {
            return false;
        }
        i++;
    }
    return true;
}

void addWord(char *word) {
    if (numWords >= MAX_WORDS) {
        printf("Error: Maximum number of words reached.\n");
        exit(1);
    }
    strcpy(words[numWords].word, word);
    words[numWords].count = 1;
    numWords++;
}

void printWords() {
    printf("Word\tFrequency\n");
    for (int i = 0; i < numWords; i++) {
        printf("%s\t%d\n", words[i].word, words[i].count);
    }
}

int main(int argc, char *argv[]) {
    if (argc!= 2) {
        printf("Usage:./program <filename>\n");
        return 1;
    }
    FILE *file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error: File not found.\n");
        return 1;
    }
    char word[MAX_WORD_LENGTH];
    char line[1000];
    while (fgets(line, sizeof(line), file)!= NULL) {
        int i = 0, j = 0;
        while (line[i]!= '\0') {
            if (isalpha(line[i])) {
                word[j] = tolower(line[i]);
                j++;
            }
            i++;
        }
        word[j] = '\0';
        if (isValidWord(word)) {
            for (int k = 0; k < numWords; k++) {
                if (strcmp(words[k].word, word) == 0) {
                    words[k].count++;
                    break;
                }
            }
        } else {
            addWord(word);
        }
    }
    fclose(file);
    printWords();
    return 0;
}