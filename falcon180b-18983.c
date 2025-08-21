//Falcon-180B DATASET v1.0 Category: Log analysis ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 512
#define MAX_NUM_KEYWORDS 10
#define MAX_KEYWORD_LENGTH 32

typedef struct {
    char keyword[MAX_KEYWORD_LENGTH];
    int count;
} Keyword;

int main(int argc, char *argv[]) {
    FILE *fp;
    char line[MAX_LINE_LENGTH];
    char *token;
    char *delim = " \t\n\r\f\v";
    Keyword keywords[MAX_NUM_KEYWORDS];
    int num_keywords = 0;
    int i;

    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    fp = fopen(argv[1], "r");
    if (fp == NULL) {
        printf("Error opening file %s\n", argv[1]);
        return 1;
    }

    while (fgets(line, MAX_LINE_LENGTH, fp)!= NULL) {
        num_keywords = 0;
        for (i = 0; i < MAX_NUM_KEYWORDS; i++) {
            keywords[i].count = 0;
        }

        token = strtok(line, delim);
        while (token!= NULL) {
            if (isalpha(token[0])) {
                int j;
                for (j = 0; j < num_keywords; j++) {
                    if (strcmp(token, keywords[j].keyword) == 0) {
                        keywords[j].count++;
                        break;
                    }
                }
                if (j == num_keywords) {
                    if (num_keywords >= MAX_NUM_KEYWORDS) {
                        printf("Too many keywords, ignoring %s\n", token);
                    } else {
                        strcpy(keywords[num_keywords].keyword, token);
                        num_keywords++;
                    }
                }
            }
            token = strtok(NULL, delim);
        }

        for (i = 0; i < num_keywords; i++) {
            printf("%s: %d\n", keywords[i].keyword, keywords[i].count);
        }
    }

    fclose(fp);
    return 0;
}