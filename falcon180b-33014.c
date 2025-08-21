//Falcon-180B DATASET v1.0 Category: Alien Language Translator ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 5000
#define MAX_WORD_LEN 20

typedef struct {
    char word[MAX_WORD_LEN];
    int count;
} Word;

Word words[MAX_WORDS];
int numWords = 0;

void addWord(char *str) {
    int i;
    for (i = 0; i < numWords; i++) {
        if (strcmp(str, words[i].word) == 0) {
            words[i].count++;
            return;
        }
    }
    if (numWords == MAX_WORDS) {
        printf("Error: maximum number of words reached.\n");
        exit(1);
    }
    strcpy(words[numWords].word, str);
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
    char ch, buf[MAX_WORD_LEN];
    int i = 0;

    fp = fopen("input.txt", "r");
    if (fp == NULL) {
        printf("Error: could not open input file.\n");
        exit(1);
    }

    while ((ch = fgetc(fp))!= EOF) {
        if (isalpha(ch)) {
            buf[i] = tolower(ch);
            i++;
        } else {
            buf[i] = '\0';
            addWord(buf);
            i = 0;
        }
    }

    if (i > 0) {
        buf[i] = '\0';
        addWord(buf);
    }

    fclose(fp);

    printWords();

    return 0;
}