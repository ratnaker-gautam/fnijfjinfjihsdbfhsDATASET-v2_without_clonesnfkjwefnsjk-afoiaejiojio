//Falcon-180B DATASET v1.0 Category: Log analysis ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_NUM_KEYWORDS 10
#define MAX_KEYWORD_LENGTH 32

typedef struct {
    char keyword[MAX_KEYWORD_LENGTH];
    int count;
} Keyword;

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <log_file>\n", argv[0]);
        exit(1);
    }

    FILE *fp = fopen(argv[1], "r");
    if (fp == NULL) {
        printf("Error: could not open file %s\n", argv[1]);
        exit(1);
    }

    char line[MAX_LINE_LENGTH];
    Keyword keywords[MAX_NUM_KEYWORDS];
    int num_keywords = 0;

    while (fgets(line, MAX_LINE_LENGTH, fp)!= NULL) {
        char *token = strtok(line, " ");
        while (token!= NULL) {
            int i;
            for (i = 0; i < num_keywords; i++) {
                if (strcmp(token, keywords[i].keyword) == 0) {
                    keywords[i].count++;
                    break;
                }
            }
            if (i == num_keywords) {
                if (num_keywords >= MAX_NUM_KEYWORDS) {
                    printf("Error: too many keywords\n");
                    exit(1);
                }
                strcpy(keywords[num_keywords].keyword, token);
                keywords[num_keywords].count = 1;
                num_keywords++;
            }
            token = strtok(NULL, " ");
        }
    }

    fclose(fp);

    printf("Keyword Counts:\n");
    for (int i = 0; i < num_keywords; i++) {
        printf("%s: %d\n", keywords[i].keyword, keywords[i].count);
    }

    return 0;
}