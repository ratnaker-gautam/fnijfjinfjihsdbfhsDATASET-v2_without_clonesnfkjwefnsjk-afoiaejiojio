//MISTRAL-7B DATASET v1.0 Category: Metadata Extractor ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1024
#define MAX_TOKEN_LENGTH 256
#define MAX_KEYWORDS 50

typedef struct {
    char keyword[MAX_TOKEN_LENGTH];
    int length;
} Keyword;

Keyword keywords[MAX_KEYWORDS];
int num_keywords = 0;

void init_keywords() {
    strcpy(keywords[num_keywords++].keyword, "const");
    strcpy(keywords[num_keywords++].keyword, "int");
    strcpy(keywords[num_keywords++].keyword, "float");
    strcpy(keywords[num_keywords++].keyword, "double");
    strcpy(keywords[num_keywords++].keyword, "char");
    strcpy(keywords[num_keywords++].keyword, "void");
    strcpy(keywords[num_keywords++].keyword, "if");
    strcpy(keywords[num_keywords++].keyword, "else");
    strcpy(keywords[num_keywords++].keyword, "while");
    strcpy(keywords[num_keywords++].keyword, "for");
    strcpy(keywords[num_keywords++].keyword, "switch");
    strcpy(keywords[num_keywords++].keyword, "case");
    strcpy(keywords[num_keywords++].keyword, "break");
    strcpy(keywords[num_keywords++].keyword, "continue");
    strcpy(keywords[num_keywords++].keyword, "return");
}

bool is_keyword(char *token) {
    for (int i = 0; i < num_keywords; i++) {
        if (strcmp(token, keywords[i].keyword) == 0) {
            return true;
        }
    }
    return false;
}

void extract_metadata(char *line) {
    char *token = strtok(line, " \t");
    bool is_metadata = false;
    int line_number = 1;

    while (token != NULL) {
        if (isdigit(*token)) {
            line_number = atoi(token);
        }

        if (is_metadata && strlen(token) > 0) {
            printf("Metadata: %s\n", token);
            break;
        }

        if (strcmp(token, "{") == 0) {
            is_metadata = true;
        }

        token = strtok(NULL, " \t");
    }

    printf("Line %d: %s\n", line_number, line);
}

int main(int argc, char **argv) {
    init_keywords();

    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    FILE *file = fopen(argv[1], "r");
    char line[MAX_LINE_LENGTH];

    if (file == NULL) {
        perror("Error opening file");
        return 1;
    }

    while (fgets(line, sizeof(line), file) != NULL) {
        extract_metadata(line);
    }

    fclose(file);
    return 0;
}