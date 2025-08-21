//Falcon-180B DATASET v1.0 Category: Metadata Extractor ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_NUM_KEYWORDS 10

typedef struct {
    char *keyword;
    int count;
} Keyword;

Keyword keywords[MAX_NUM_KEYWORDS];
int num_keywords = 0;

void add_keyword(char *keyword) {
    if (num_keywords >= MAX_NUM_KEYWORDS) {
        printf("Error: too many keywords specified.\n");
        exit(1);
    }
    keywords[num_keywords].keyword = strdup(keyword);
    keywords[num_keywords].count = 0;
    num_keywords++;
}

int get_keyword_index(char *keyword) {
    for (int i = 0; i < num_keywords; i++) {
        if (strcmp(keyword, keywords[i].keyword) == 0) {
            return i;
        }
    }
    return -1;
}

void process_line(char *line) {
    char *token = strtok(line, " \t\n\r\f");
    while (token!= NULL) {
        int keyword_index = get_keyword_index(token);
        if (keyword_index >= 0) {
            keywords[keyword_index].count++;
        }
        token = strtok(NULL, " \t\n\r\f");
    }
}

void print_metadata() {
    for (int i = 0; i < num_keywords; i++) {
        printf("%s: %d\n", keywords[i].keyword, keywords[i].count);
    }
}

int main(int argc, char **argv) {
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        exit(1);
    }

    FILE *fp = fopen(argv[1], "r");
    if (fp == NULL) {
        printf("Error: could not open file '%s'.\n", argv[1]);
        exit(1);
    }

    char line[MAX_LINE_LENGTH];
    while (fgets(line, MAX_LINE_LENGTH, fp)!= NULL) {
        process_line(line);
    }

    fclose(fp);
    print_metadata();

    for (int i = 0; i < num_keywords; i++) {
        free(keywords[i].keyword);
    }
    return 0;
}