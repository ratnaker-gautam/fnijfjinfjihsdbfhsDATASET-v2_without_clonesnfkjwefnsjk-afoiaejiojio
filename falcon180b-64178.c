//Falcon-180B DATASET v1.0 Category: Metadata Extractor ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LEN 1024
#define MAX_KEYWORDS 10
#define MAX_KEYWORD_LEN 32

typedef struct {
    char keyword[MAX_KEYWORD_LEN];
    int count;
} Keyword;

Keyword keywords[MAX_KEYWORDS];
int num_keywords;

void add_keyword(char *keyword) {
    int i;
    for (i = 0; i < num_keywords; i++) {
        if (strcmp(keyword, keywords[i].keyword) == 0) {
            keywords[i].count++;
            return;
        }
    }
    if (num_keywords >= MAX_KEYWORDS) {
        printf("Error: Too many keywords.\n");
        exit(1);
    }
    strcpy(keywords[num_keywords].keyword, keyword);
    keywords[num_keywords].count = 1;
    num_keywords++;
}

void print_keywords() {
    int i;
    printf("Keywords:\n");
    for (i = 0; i < num_keywords; i++) {
        printf("%s: %d\n", keywords[i].keyword, keywords[i].count);
    }
}

int is_keyword(char *word) {
    int i;
    for (i = 0; i < num_keywords; i++) {
        if (strcmp(word, keywords[i].keyword) == 0) {
            return 1;
        }
    }
    return 0;
}

void extract_metadata(char *filename) {
    FILE *fp;
    char line[MAX_LINE_LEN];
    char *word;
    fp = fopen(filename, "r");
    if (fp == NULL) {
        printf("Error: Could not open file.\n");
        exit(1);
    }
    while (fgets(line, MAX_LINE_LEN, fp)!= NULL) {
        word = strtok(line, " \t\n\r\f");
        while (word!= NULL) {
            if (isalpha(word[0])) {
                add_keyword(word);
            }
            word = strtok(NULL, " \t\n\r\f");
        }
    }
    fclose(fp);
}

int main(int argc, char *argv[]) {
    int i;
    if (argc < 2) {
        printf("Usage: %s filename [keywords...]\n", argv[0]);
        exit(1);
    }
    extract_metadata(argv[1]);
    if (argc > 2) {
        for (i = 2; i < argc; i++) {
            add_keyword(argv[i]);
        }
    }
    print_keywords();
    return 0;
}