//GPT-4o-mini DATASET v1.0 Category: Syntax parsing ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE 256
#define MAX_WORD 64

void clear_newline(char *str) {
    str[strcspn(str, "\n")] = 0;
}

int is_keyword(const char *word) {
    const char *keywords[] = {"int", "float", "double", "return", "if", "else", "while", "for", "void", "break", "continue", NULL};
    for (int i = 0; keywords[i] != NULL; i++) {
        if (strcmp(word, keywords[i]) == 0) {
            return 1; // it's a keyword
        }
    }
    return 0; // not a keyword
}

void parse_line(const char *line) {
    char word[MAX_WORD];
    int idx = 0;
    int in_word = 0;

    printf("\nParsing the line: \"%s\"\n", line);

    for (int i = 0; line[i] != '\0'; i++) {
        if (isalnum(line[i]) || line[i] == '_') {
            word[idx++] = line[i];
            in_word = 1;
        } else {
            if (in_word) {
                word[idx] = '\0'; // null-terminate the word
                idx = 0;
                if (is_keyword(word)) {
                    printf("Found a keyword: %s\n", word);
                } else {
                    printf("Found an identifier: %s\n", word);
                }
            }
            in_word = 0; // reset
            if (line[i] == ' ' || line[i] == '\t') continue; // skip whitespace

            // Check for operators or punctuation
            if (strchr("+-*/=();{}", line[i])) {
                printf("Found an operator/punctuation: %c\n", line[i]);
            }
        }
    }

    // Check if the line ends with a word
    if (in_word) {
        word[idx] = '\0';
        if (is_keyword(word)) {
            printf("Found a keyword: %s\n", word);
        } else {
            printf("Found an identifier: %s\n", word);
        }
    }
}

void parse_code(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Failed to open file");
        exit(EXIT_FAILURE);
    }

    char line[MAX_LINE];
    int line_number = 0;

    while (fgets(line, sizeof(line), file)) {
        line_number++;
        clear_newline(line); // remove the newline character
        printf("Processing line %d...\n", line_number);
        parse_line(line);
    }

    fclose(file);
    printf("\nFinished parsing the file: %s\n", filename);
}

int main() {
    const char *filename = "example.c";

    printf("Welcome to the C Syntax Parser!\n");
    printf("Let's parse the file: %s\n", filename);
    parse_code(filename);

    return 0;
}