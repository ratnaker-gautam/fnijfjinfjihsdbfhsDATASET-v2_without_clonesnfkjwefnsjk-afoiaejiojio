//Falcon-180B DATASET v1.0 Category: Text processing ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <locale.h>

#define MAX_LINE_LENGTH 1024
#define MAX_KEYWORDS 100
#define MAX_KEYWORD_LENGTH 32

typedef struct {
    char keyword[MAX_KEYWORD_LENGTH];
    int count;
} KeywordCount;

int main() {
    setlocale(LC_ALL, "");

    FILE *inputFile = fopen("input.txt", "r");
    if (inputFile == NULL) {
        printf("Error opening input file.\n");
        exit(1);
    }

    char line[MAX_LINE_LENGTH];
    char *keywords[MAX_KEYWORDS];
    int numKeywords = 0;
    KeywordCount counts[MAX_KEYWORDS];

    while (fgets(line, MAX_LINE_LENGTH, inputFile)!= NULL) {
        char *token = strtok(line, " \t\n\r\f\v");
        while (token!= NULL) {
            int keywordIndex = -1;
            for (int i = 0; i < numKeywords; i++) {
                if (strcmp(token, keywords[i]) == 0) {
                    keywordIndex = i;
                    break;
                }
            }

            if (keywordIndex == -1) {
                if (numKeywords >= MAX_KEYWORDS) {
                    printf("Maximum number of keywords reached.\n");
                    exit(1);
                }
                strcpy(keywords[numKeywords], token);
                numKeywords++;
            } else {
                counts[keywordIndex].count++;
            }

            token = strtok(NULL, " \t\n\r\f\v");
        }
    }

    fclose(inputFile);

    printf("Keyword counts:\n");
    for (int i = 0; i < numKeywords; i++) {
        printf("%s: %d\n", keywords[i], counts[i].count);
    }

    return 0;
}