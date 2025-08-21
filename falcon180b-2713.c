//Falcon-180B DATASET v1.0 Category: Metadata Extractor ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1024

// Function prototypes
int is_valid_identifier(char *str);
void extract_metadata(FILE *fp, char *filename);

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    char *filename = argv[1];
    FILE *fp = fopen(filename, "r");
    if (fp == NULL) {
        fprintf(stderr, "Error: could not open file '%s'.\n", filename);
        return 1;
    }

    extract_metadata(fp, filename);

    fclose(fp);
    return 0;
}

int is_valid_identifier(char *str) {
    int len = strlen(str);
    if (len == 0) {
        return 0;
    }

    if (!isalpha(str[0])) {
        return 0;
    }

    for (int i = 1; i < len; i++) {
        if (!isalnum(str[i]) && str[i]!= '_') {
            return 0;
        }
    }

    return 1;
}

void extract_metadata(FILE *fp, char *filename) {
    char line[MAX_LINE_LENGTH];
    char *token;
    int lineno = 0;

    while (fgets(line, MAX_LINE_LENGTH, fp)!= NULL) {
        lineno++;

        // Remove newline character from end of line
        line[strcspn(line, "\n")] = '\0';

        // Skip empty lines and comments
        if (line[0] == '\0' || line[0] == '#') {
            continue;
        }

        // Extract function definitions
        token = strtok(line, " \t\n\r");
        while (token!= NULL) {
            if (is_valid_identifier(token)) {
                printf("Function definition: %s\n", token);
            }
            token = strtok(NULL, " \t\n\r");
        }

        // Extract variable declarations
        token = strtok(line, " \t\n\r");
        while (token!= NULL) {
            if (is_valid_identifier(token)) {
                printf("Variable declaration: %s\n", token);
            }
            token = strtok(NULL, " \t\n\r");
        }
    }
}