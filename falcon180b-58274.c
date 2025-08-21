//Falcon-180B DATASET v1.0 Category: Metadata Extractor ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1024
#define MAX_KEYWORD_LENGTH 50
#define MAX_KEYWORDS 100

typedef struct {
    char *keyword;
    int line_count;
} keyword_t;

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <file_name>\n", argv[0]);
        return 1;
    }

    FILE *fp = fopen(argv[1], "r");
    if (fp == NULL) {
        printf("Error opening file.\n");
        return 1;
    }

    char line[MAX_LINE_LENGTH];
    char *token;
    keyword_t keywords[MAX_KEYWORDS];
    int num_keywords = 0;

    while (fgets(line, MAX_LINE_LENGTH, fp)!= NULL) {
        int line_num = 0;
        while ((token = strtok(line + line_num, " \t\n\r\f\v"))!= NULL) {
            int keyword_len = strlen(token);
            if (keyword_len > MAX_KEYWORD_LENGTH) {
                printf("Error: Keyword '%s' is too long.\n", token);
                return 1;
            }

            for (int i = 0; i < num_keywords; ++i) {
                if (strcmp(keywords[i].keyword, token) == 0) {
                    keywords[i].line_count++;
                    break;
                }
            }

            if (num_keywords >= MAX_KEYWORDS) {
                printf("Error: Too many keywords.\n");
                return 1;
            }

            keywords[num_keywords].keyword = strdup(token);
            keywords[num_keywords].line_count = 1;
            num_keywords++;
        }
        line_num += strlen(line);
    }

    fclose(fp);

    printf("Keyword\t\tCount\n");
    for (int i = 0; i < num_keywords; ++i) {
        printf("%s\t\t%d\n", keywords[i].keyword, keywords[i].line_count);
    }

    return 0;
}