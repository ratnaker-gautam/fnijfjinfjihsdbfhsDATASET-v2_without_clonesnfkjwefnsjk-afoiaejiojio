//Falcon-180B DATASET v1.0 Category: Spell checking ; Style: relaxed
#include <stdio.h>
#include <ctype.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 10000
#define MAX_WORD_LENGTH 100

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} Word;

Word words[MAX_WORDS];
int numWords = 0;

void addWord(char *word) {
    int i;
    for (i = 0; i < numWords; i++) {
        if (strcmp(word, words[i].word) == 0) {
            words[i].count++;
            return;
        }
    }
    if (numWords == MAX_WORDS) {
        printf("Error: Maximum number of words reached.\n");
        exit(1);
    }
    strcpy(words[numWords].word, word);
    words[numWords].count = 1;
    numWords++;
}

void printWords() {
    int i;
    for (i = 0; i < numWords; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }
}

int main() {
    FILE *fp;
    char line[MAX_WORD_LENGTH];
    char word[MAX_WORD_LENGTH];
    int i, j, k, len;

    fp = fopen("input.txt", "r");
    if (fp == NULL) {
        printf("Error: Could not open input file.\n");
        exit(1);
    }

    while (fgets(line, MAX_WORD_LENGTH, fp)!= NULL) {
        len = strlen(line);
        for (i = 0; i < len; i++) {
            if (isalpha(line[i])) {
                j = i;
                while (isalpha(line[j])) {
                    j++;
                }
                k = 0;
                while (j > i) {
                    word[k] = tolower(line[--j]);
                    k++;
                }
                word[k] = '\0';
                addWord(word);
            }
        }
    }

    fclose(fp);

    printWords();

    return 0;
}