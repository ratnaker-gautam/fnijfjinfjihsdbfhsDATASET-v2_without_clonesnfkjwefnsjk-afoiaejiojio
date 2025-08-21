//MISTRAL-7B DATASET v1.0 Category: Metadata Extractor ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_LINE_LENGTH 1024
#define KEYWORDS_LENGTH 32

typedef struct {
    char name[KEYWORDS_LENGTH];
    int line_number;
} keyword;

bool is_keyword(char *word) {
    static keyword keywords[] = {
        {"if", 0}, {"else", 0}, {"while", 0}, {"for", 0}, {"switch", 0},
        {"case", 0}, {"default", 0}, {"int", 0}, {"float", 0}, {"double", 0},
        {"char", 0}, {"void", 0}, {"const", 0}, {"static", 0}, {"return", 0},
        {"void", 0}, {"printf", 0}, {"scanf", 0}
    };

    for (int i = 0; i < sizeof(keywords) / sizeof(keyword); i++) {
        if (strcmp(keywords[i].name, word) == 0) {
            keywords[i].line_number = 1;
            return true;
        }
    }

    return false;
}

void extract_metadata(char *filename) {
    FILE *file = fopen(filename, "r");
    char line[MAX_LINE_LENGTH];
    int line_number = 1;
    char word[KEYWORDS_LENGTH];

    if (file == NULL) {
        fprintf(stderr, "Error opening file %s\n", filename);
        return;
    }

    while (fgets(line, MAX_LINE_LENGTH, file) != NULL) {
        char *token = strtok(line, " \t\n");
        while (token != NULL) {
            for (int i = 0; i < strlen(token); i++) {
                token[i] = tolower(token[i]);
            }
            if (is_keyword(token)) {
                printf("%s found at line %d of %s\n", token, line_number);
            }
            token = strtok(NULL, " \t\n");
        }
        line_number++;
    }

    fclose(file);
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    extract_metadata(argv[1]);
    return 0;
}