//Falcon-180B DATASET v1.0 Category: Resume Parsing System ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_TOKENS 1000
#define MAX_KEYWORDS 100

typedef struct {
    char *name;
    int len;
} token_t;

typedef struct {
    char *keyword;
    int len;
    int id;
} keyword_t;

token_t tokens[MAX_TOKENS];
int num_tokens = 0;

keyword_t keywords[MAX_KEYWORDS];
int num_keywords = 0;

void add_token(char *str, int len) {
    if (num_tokens >= MAX_TOKENS) {
        printf("Error: Too many tokens\n");
        exit(1);
    }
    tokens[num_tokens].name = str;
    tokens[num_tokens].len = len;
    num_tokens++;
}

void add_keyword(char *str, int len, int id) {
    if (num_keywords >= MAX_KEYWORDS) {
        printf("Error: Too many keywords\n");
        exit(1);
    }
    keywords[num_keywords].keyword = str;
    keywords[num_keywords].len = len;
    keywords[num_keywords].id = id;
    num_keywords++;
}

int is_keyword(char *str, int len) {
    for (int i = 0; i < num_keywords; i++) {
        if (len == keywords[i].len && strncmp(str, keywords[i].keyword, len) == 0) {
            return keywords[i].id;
        }
    }
    return -1;
}

int main(int argc, char **argv) {
    if (argc < 2) {
        printf("Usage: %s [filename]\n", argv[0]);
        exit(1);
    }

    FILE *fp = fopen(argv[1], "r");
    if (fp == NULL) {
        printf("Error: Could not open file\n");
        exit(1);
    }

    char line[1024];
    while (fgets(line, sizeof(line), fp)!= NULL) {
        int len = strlen(line);
        char *token = strtok(line, " \t\r\n");
        while (token!= NULL) {
            add_token(token, len);
            int keyword_id = is_keyword(token, len);
            if (keyword_id!= -1) {
                printf("%s (%d)\n", token, keyword_id);
            } else {
                printf("%s\n", token);
            }
            token = strtok(NULL, " \t\r\n");
        }
    }

    fclose(fp);
    return 0;
}