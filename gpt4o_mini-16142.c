//GPT-4o-mini DATASET v1.0 Category: Syntax parsing ; Style: lively
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_LINES 100
#define MAX_LENGTH 256

void parse_line(char *line) {
    // Check for variable declarations
    if (strstr(line, "int ") || strstr(line, "float ") || strstr(line, "char ")) {
        printf("[VAR DECLARATION] -> %s", line);
    }
    // Check for functions
    else if (strstr(line, "(") && strstr(line, ")") && strstr(line, "{")) {
        printf("[FUNCTION] -> %s", line);
    }
    // Check for if statements
    else if (strstr(line, "if(")) {
        printf("[IF STATEMENT] -> %s", line);
    }
    // Check for for loops
    else if (strstr(line, "for(")) {
        printf("[FOR LOOP] -> %s", line);
    }
}

void read_code(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Error opening file");
        return;
    }

    char line[MAX_LENGTH];
    while (fgets(line, sizeof(line), file)) {
        parse_line(line);
    }

    fclose(file);
}

void display_help() {
    printf("=== C Syntax Parser ===\n");
    printf("Usage: ./cparser <source_file.c>\n");
    printf("This program will read a C source file and display basic syntax structures like:\n");
    printf("1. Variable declarations\n");
    printf("2. Function definitions\n");
    printf("3. If statements\n");
    printf("4. For loops\n\n");
    printf("Example source file content:\n");
    printf("int main() {\n");
    printf("  int x = 0;\n");
    printf("  if (x < 10) {\n");
    printf("    for (int i = 0; i < x; i++) {\n");
    printf("      x++;\n");
    printf("    }\n");
    printf("  }\n");
    printf("}\n\n");
}

int main(int argc, char **argv) {
    if (argc != 2) {
        display_help();
        return 1;
    }

    const char *source_file = argv[1];
    read_code(source_file);

    return 0;
}