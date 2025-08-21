//MISTRAL-7B DATASET v1.0 Category: Metadata Extractor ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1024
#define KEYWORD_LENGTH 20

typedef struct {
    char name[KEYWORD_LENGTH];
    int line_number;
} Metadata;

void extract_keyword(char *line, Metadata *metadata) {
    char keyword[KEYWORD_LENGTH];
    int i = 0;

    while (isspace(*line)) line++;

    if (*line == '/' && *(line + 1) == '*') {
        line += 2;
        while (*line != '*' || *(line + 1) != '/') line++;
        line += 2;
        return;
    }

    while (isalpha(*line) || isdigit(*line) || *line == '_') {
        keyword[i++] = *line;
        keyword[i] = '\0';
        line++;
    }

    strcpy(metadata->name, keyword);
    metadata->line_number = __LINE__;
}

int main(int argc, char *argv[]) {
    FILE *file;
    char line[MAX_LINE_LENGTH];
    Metadata metadata;

    if (argc != 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    file = fopen(argv[1], "r");
    if (file == NULL) {
        perror("Error opening file");
        return 1;
    }

    printf("---\n");
    printf("Romantic C Metadata Extractor\n");
    printf("---\n");

    while (fgets(line, MAX_LINE_LENGTH, file)) {
        extract_keyword(line, &metadata);
        if (strcmp(metadata.name, "love") == 0 || strcmp(metadata.name, "affection") == 0) {
            printf("%s: %s (line %d)\n", metadata.name, line, metadata.line_number);
        }
    }

    fclose(file);
    return 0;
}