//Falcon-180B DATASET v1.0 Category: Log analysis ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_KEYWORDS 10
#define MAX_KEYWORD_LENGTH 20

typedef struct {
    char keyword[MAX_KEYWORD_LENGTH];
    int count;
} keyword_t;

int main(int argc, char *argv[]) {
    FILE *fp;
    char line[MAX_LINE_LENGTH];
    char *token;
    keyword_t keywords[MAX_KEYWORDS];
    int num_keywords = 0;
    int i;

    if (argc < 2) {
        fprintf(stderr, "Usage: %s logfile\n", argv[0]);
        exit(1);
    }

    fp = fopen(argv[1], "r");
    if (fp == NULL) {
        fprintf(stderr, "Error: Could not open logfile %s\n", argv[1]);
        exit(1);
    }

    while (fgets(line, MAX_LINE_LENGTH, fp)!= NULL) {
        token = strtok(line, " \t\r\n");
        while (token!= NULL) {
            for (i = 0; i < num_keywords; i++) {
                if (strcmp(token, keywords[i].keyword) == 0) {
                    keywords[i].count++;
                    break;
                }
            }
            if (i == num_keywords) {
                if (num_keywords >= MAX_KEYWORDS) {
                    fprintf(stderr, "Error: Maximum number of keywords reached\n");
                    exit(1);
                }
                strcpy(keywords[num_keywords].keyword, token);
                keywords[num_keywords].count = 1;
                num_keywords++;
            }
            token = strtok(NULL, " \t\r\n");
        }
    }

    fclose(fp);

    for (i = 0; i < num_keywords; i++) {
        printf("%s: %d\n", keywords[i].keyword, keywords[i].count);
    }

    return 0;
}