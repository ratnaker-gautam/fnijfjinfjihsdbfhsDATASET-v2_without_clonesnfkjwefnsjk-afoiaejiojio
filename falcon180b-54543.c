//Falcon-180B DATASET v1.0 Category: Metadata Extractor ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_LINE_LENGTH 256
#define MAX_KEYWORDS 10
#define MAX_KEYWORD_LENGTH 20

typedef struct {
    char keyword[MAX_KEYWORD_LENGTH];
    int count;
} Keyword;

Keyword keywords[MAX_KEYWORDS];
int numKeywords = 0;

bool isKeyword(char* str) {
    for (int i = 0; i < numKeywords; i++) {
        if (strcmp(str, keywords[i].keyword) == 0) {
            return true;
        }
    }
    return false;
}

void addKeyword(char* keyword) {
    if (numKeywords >= MAX_KEYWORDS) {
        printf("Error: Too many keywords\n");
        exit(1);
    }
    strcpy(keywords[numKeywords].keyword, keyword);
    keywords[numKeywords].count = 0;
    numKeywords++;
}

void processLine(char* line) {
    char* word = strtok(line, " ");
    while (word!= NULL) {
        if (isKeyword(word)) {
            for (int i = 0; i < numKeywords; i++) {
                if (strcmp(keywords[i].keyword, word) == 0) {
                    keywords[i].count++;
                    break;
                }
            }
        }
        word = strtok(NULL, " ");
    }
}

void printResults() {
    printf("Keyword Counts:\n");
    for (int i = 0; i < numKeywords; i++) {
        printf("%s: %d\n", keywords[i].keyword, keywords[i].count);
    }
}

int main() {
    char line[MAX_LINE_LENGTH];
    while (fgets(line, MAX_LINE_LENGTH, stdin)) {
        processLine(line);
    }
    printResults();
    return 0;
}