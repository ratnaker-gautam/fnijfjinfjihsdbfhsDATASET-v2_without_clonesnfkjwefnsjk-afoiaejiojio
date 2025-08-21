//LLAMA2-13B DATASET v1.0 Category: Syntax parsing ; Style: accurate
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

// Function to parse a C syntax line and print the parsed results
void parse_c_line(char *line) {
    // Tokenize the line into individual words
    char *words[10];
    int i = 0;
    while (isspace(line[i])) {
        i++;
    }
    while (i < strlen(line)) {
        words[i] = line + i;
        while (!isspace(words[i][0])) {
            i++;
        }
        i++;
    }

    // Check if the line is a keyword
    if (strcmp(words[0], "int") == 0) {
        printf("Keyword: int\n");
    } else if (strcmp(words[0], "float") == 0) {
        printf("Keyword: float\n");
    } else if (strcmp(words[0], "double") == 0) {
        printf("Keyword: double\n");
    } else if (strcmp(words[0], "char") == 0) {
        printf("Keyword: char\n");
    } else if (strcmp(words[0], "void") == 0) {
        printf("Keyword: void\n");
    } else if (strcmp(words[0], "if") == 0) {
        printf("Keyword: if\n");
    } else if (strcmp(words[0], "else") == 0) {
        printf("Keyword: else\n");
    } else if (strcmp(words[0], "while") == 0) {
        printf("Keyword: while\n");
    } else if (strcmp(words[0], "for") == 0) {
        printf("Keyword: for\n");
    } else if (strcmp(words[0], "switch") == 0) {
        printf("Keyword: switch\n");
    } else {
        printf("Unknown keyword %s\n", words[0]);
    }

    // Check if the line is a literal
    if (strcmp(words[1], "1.0") == 0) {
        printf("Literal: 1.0\n");
    } else if (strcmp(words[1], "2.0") == 0) {
        printf("Literal: 2.0\n");
    } else if (strcmp(words[1], "3.14") == 0) {
        printf("Literal: 3.14\n");
    } else {
        printf("Unknown literal %s\n", words[1]);
    }

    // Check if the line is a identifier
    if (strcmp(words[2], "x") == 0) {
        printf("Identifier: x\n");
    } else if (strcmp(words[2], "y") == 0) {
        printf("Identifier: y\n");
    } else if (strcmp(words[2], "z") == 0) {
        printf("Identifier: z\n");
    } else {
        printf("Unknown identifier %s\n", words[2]);
    }
}

int main() {
    char line[] = "int x = 3.14; while (x > 2.0) { if (x > 1.0) { printf(\"x is greater than 1.0\"); } }";
    parse_c_line(line);
    return 0;
}