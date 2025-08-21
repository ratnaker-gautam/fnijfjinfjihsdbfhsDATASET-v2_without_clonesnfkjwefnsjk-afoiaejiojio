//Falcon-180B DATASET v1.0 Category: Metadata Extractor ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1024
#define MAX_NUM_KEYWORDS 100

typedef struct {
    char *name;
    int line_num;
    int num_occurrences;
} Keyword;

void add_keyword(Keyword *keywords, int num_keywords, char *name) {
    for (int i = 0; i < num_keywords; i++) {
        if (strcmp(keywords[i].name, name) == 0) {
            keywords[i].num_occurrences++;
            return;
        }
    }
    if (num_keywords >= MAX_NUM_KEYWORDS) {
        printf("Error: Maximum number of keywords reached.\n");
        exit(1);
    }
    keywords[num_keywords].name = strdup(name);
    keywords[num_keywords].line_num = 0;
    keywords[num_keywords].num_occurrences = 1;
    num_keywords++;
}

void print_keywords(Keyword *keywords, int num_keywords) {
    for (int i = 0; i < num_keywords; i++) {
        printf("%s: %d occurrence(s)\n", keywords[i].name, keywords[i].num_occurrences);
    }
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Error: Please provide a filename as an argument.\n");
        return 1;
    }
    FILE *file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error: Could not open file '%s'.\n", argv[1]);
        return 1;
    }
    char line[MAX_LINE_LENGTH];
    int line_num = 1;
    int num_keywords = 0;
    Keyword keywords[MAX_NUM_KEYWORDS];
    while (fgets(line, MAX_LINE_LENGTH, file)!= NULL) {
        int len = strlen(line);
        if (len > 0 && line[len - 1] == '\n') {
            line[--len] = '\0';
        }
        char *ptr = line;
        while ((ptr = strtok(ptr, " \t\r\n\f\v"))!= NULL) {
            int keyword_len = strlen(ptr);
            if (keyword_len > 0 && isalpha(ptr[0])) {
                add_keyword(keywords, num_keywords, ptr);
            }
        }
        line_num++;
    }
    fclose(file);
    print_keywords(keywords, num_keywords);
    return 0;
}