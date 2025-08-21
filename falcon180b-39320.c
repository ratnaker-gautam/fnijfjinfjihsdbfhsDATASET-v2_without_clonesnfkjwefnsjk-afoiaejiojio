//Falcon-180B DATASET v1.0 Category: Cat Language Translator ; Style: creative
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

#define MAX_TOKENS 100
#define MAX_WORD_LENGTH 20
#define MAX_LINE_LENGTH 1000

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

typedef struct {
    char *tokens[MAX_TOKENS];
    int numTokens;
} TokenList;

void tokenize(char *line, TokenList *tokenList) {
    char *token = strtok(line, ",.?!;:");
    int numTokens = 0;

    while (token!= NULL) {
        if (numTokens >= MAX_TOKENS) {
            printf("Error: maximum number of tokens reached.\n");
            exit(1);
        }
        strcpy(tokenList->tokens[numTokens], token);
        numTokens++;
        token = strtok(NULL, ",.?!;:");
    }

    tokenList->numTokens = numTokens;
}

void countWords(TokenList *tokenList, WordCount *wordCounts, int numWordCounts) {
    for (int i = 0; i < tokenList->numTokens; i++) {
        int found = 0;
        for (int j = 0; j < numWordCounts; j++) {
            if (strcmp(tokenList->tokens[i], wordCounts[j].word) == 0) {
                wordCounts[j].count++;
                found = 1;
                break;
            }
        }
        if (!found) {
            strcpy(wordCounts[numWordCounts].word, tokenList->tokens[i]);
            wordCounts[numWordCounts].count = 1;
            numWordCounts++;
        }
    }
}

void printWordCounts(WordCount *wordCounts, int numWordCounts) {
    for (int i = 0; i < numWordCounts; i++) {
        printf("%s: %d\n", wordCounts[i].word, wordCounts[i].count);
    }
}

int main() {
    FILE *file;
    char line[MAX_LINE_LENGTH];
    TokenList tokenList;
    WordCount wordCounts[MAX_WORD_LENGTH];
    int numWordCounts = 0;

    file = fopen("input.txt", "r");
    if (file == NULL) {
        printf("Error: could not open file.\n");
        exit(1);
    }

    while (fgets(line, MAX_LINE_LENGTH, file)!= NULL) {
        tokenize(line, &tokenList);
        countWords(&tokenList, wordCounts, numWordCounts);
        numWordCounts += tokenList.numTokens;
    }

    fclose(file);
    printWordCounts(wordCounts, numWordCounts);

    return 0;
}