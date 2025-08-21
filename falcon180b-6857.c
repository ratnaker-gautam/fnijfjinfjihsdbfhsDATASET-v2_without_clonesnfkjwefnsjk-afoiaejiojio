//Falcon-180B DATASET v1.0 Category: Metadata Extractor ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1000
#define MAX_KEYWORD_LENGTH 50
#define MAX_KEYWORDS 100

typedef struct {
    char keyword[MAX_KEYWORD_LENGTH];
    int count;
} Keyword;

int main(int argc, char *argv[]) {
    FILE *inputFile;
    char line[MAX_LINE_LENGTH];
    char *token;
    int i = 0;
    int numKeywords = 0;
    Keyword keywords[MAX_KEYWORDS];

    // Open input file
    if (argc!= 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }
    inputFile = fopen(argv[1], "r");
    if (inputFile == NULL) {
        printf("Error opening file: %s\n", argv[1]);
        return 1;
    }

    // Read in keywords
    while (fgets(line, MAX_LINE_LENGTH, inputFile)!= NULL) {
        token = strtok(line, " ");
        while (token!= NULL) {
            if (numKeywords >= MAX_KEYWORDS) {
                printf("Error: Too many keywords. Maximum is %d.\n", MAX_KEYWORDS);
                fclose(inputFile);
                return 1;
            }
            strcpy(keywords[numKeywords].keyword, token);
            keywords[numKeywords].count = 0;
            numKeywords++;
            token = strtok(NULL, " ");
        }
    }

    // Count occurrences of keywords
    while (fgets(line, MAX_LINE_LENGTH, inputFile)!= NULL) {
        token = strtok(line, " ");
        while (token!= NULL) {
            for (i = 0; i < numKeywords; i++) {
                if (strcmp(token, keywords[i].keyword) == 0) {
                    keywords[i].count++;
                    break;
                }
            }
            token = strtok(NULL, " ");
        }
    }

    // Print results
    printf("Keyword\tCount\n");
    for (i = 0; i < numKeywords; i++) {
        printf("%s\t%d\n", keywords[i].keyword, keywords[i].count);
    }

    fclose(inputFile);
    return 0;
}