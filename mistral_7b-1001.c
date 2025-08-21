//MISTRAL-7B DATASET v1.0 Category: Word Frequency Counter ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 10000
#define WORD_LENGTH 50

typedef struct {
    char word[WORD_LENGTH];
    int count;
} Word;

void toLowerCase(char *str) {
    int i;

    for (i = 0; str[i]; i++) {
        str[i] = tolower(str[i]);
    }
}

int isDelimiter(char c) {
    return (c == ' ' || c == '\t' || c == '\n');
}

int isAlpha(char c) {
    return (isalpha(c) || isdigit(c) || c == '_');
}

int getNextWord(char *line, Word *words, int *numWords, int index) {
    int i, len, start;

    for (i = index; isDelimiter(line[i]); i++) {}
    start = i;

    len = 0;
    while (isAlpha(line[i]) || line[i] == '_') {
        i++;
        len++;
    }

    if (len > 0) {
        strncpy(words[*numWords].word, &line[start], len);
        words[*numWords].word[len] = '\0';
        toLowerCase(&words[*numWords].word[0]);
        (*numWords)++;

        if (*numWords >= MAX_WORDS) {
            printf("Error: maximum number of words reached.\n");
            exit(EXIT_FAILURE);
        }
    }

    return i;
}

void printWordCounts(Word *words, int numWords) {
    int i;

    for (i = 0; i < numWords; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
        words[i].count = 0;
    }
}

int main() {
    FILE *fp;
    char line[1024];
    Word words[MAX_WORDS];
    int numWords = 0;

    if ((fp = fopen("input.txt", "r")) == NULL) {
        printf("Error: unable to open file.\n");
        exit(EXIT_FAILURE);
    }

    while (fgets(line, sizeof(line), fp) != NULL) {
        int i = 0;

        while ((i = getNextWord(line, words, &numWords, i)) < strlen(line)) {}
    }

    fclose(fp);
    printWordCounts(words, numWords);

    return EXIT_SUCCESS;
}