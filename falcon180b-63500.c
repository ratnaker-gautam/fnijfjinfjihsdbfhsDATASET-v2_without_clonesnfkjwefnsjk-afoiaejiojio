//Falcon-180B DATASET v1.0 Category: Resume Parsing System ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_KEYWORDS 100

typedef struct {
    char *keyword;
    int count;
} Keyword;

Keyword keywords[MAX_KEYWORDS];
int numKeywords = 0;

void addKeyword(char *keyword) {
    if (numKeywords >= MAX_KEYWORDS) {
        printf("Error: Too many keywords specified.\n");
        exit(1);
    }
    keywords[numKeywords].keyword = strdup(keyword);
    keywords[numKeywords].count = 0;
    numKeywords++;
}

void parseLine(char *line) {
    char *token;
    int i;
    for (i = 0; i < numKeywords; i++) {
        keywords[i].count = 0;
    }
    token = strtok(line, " ");
    while (token!= NULL) {
        int j;
        for (j = 0; j < numKeywords; j++) {
            if (strcmp(token, keywords[j].keyword) == 0) {
                keywords[j].count++;
                break;
            }
        }
        token = strtok(NULL, " ");
    }
}

void printResults() {
    int i;
    for (i = 0; i < numKeywords; i++) {
        printf("%s: %d\n", keywords[i].keyword, keywords[i].count);
    }
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        exit(1);
    }
    FILE *file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error: Could not open file '%s'.\n", argv[1]);
        exit(1);
    }
    char line[MAX_LINE_LENGTH];
    while (fgets(line, MAX_LINE_LENGTH, file)!= NULL) {
        parseLine(line);
    }
    fclose(file);
    printResults();
    return 0;
}