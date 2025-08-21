//Falcon-180B DATASET v1.0 Category: Metadata Extractor ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 256
#define MAX_KEYWORD_LENGTH 32
#define MAX_KEYWORD_COUNT 100

typedef struct {
    char *name;
    int line_number;
} Keyword;

int keyword_count = 0;
Keyword keywords[MAX_KEYWORD_COUNT];

void add_keyword(char *name) {
    if (keyword_count >= MAX_KEYWORD_COUNT) {
        printf("Error: too many keywords.\n");
        exit(1);
    }

    keywords[keyword_count].name = strdup(name);
    keywords[keyword_count].line_number = 0;
    keyword_count++;
}

int is_keyword(char *name) {
    for (int i = 0; i < keyword_count; i++) {
        if (strcmp(name, keywords[i].name) == 0) {
            return 1;
        }
    }

    return 0;
}

void print_keywords() {
    for (int i = 0; i < keyword_count; i++) {
        printf("%s\n", keywords[i].name);
    }
}

void extract_metadata(char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        printf("Error: could not open file.\n");
        exit(1);
    }

    char line[MAX_LINE_LENGTH];
    int line_number = 0;

    while (fgets(line, MAX_LINE_LENGTH, file)) {
        line_number++;

        char *token = strtok(line, " \t\n\r\f\v");
        while (token!= NULL) {
            if (isalpha(token[0])) {
                if (is_keyword(token)) {
                    keywords[keyword_count - 1].line_number = line_number;
                } else {
                    add_keyword(token);
                }
            }

            token = strtok(NULL, " \t\n\r\f\v");
        }
    }

    fclose(file);
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        exit(1);
    }

    extract_metadata(argv[1]);

    printf("Keywords:\n");
    print_keywords();

    return 0;
}