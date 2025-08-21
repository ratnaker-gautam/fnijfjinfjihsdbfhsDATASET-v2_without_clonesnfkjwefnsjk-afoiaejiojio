//GPT-4o-mini DATASET v1.0 Category: Syntax parsing ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1024

void parse_line(const char *line, int *func_count, int *var_count, int *if_count, int *for_count) {
    // Check for function definition
    if (strstr(line, "void") || strstr(line, "int") || strstr(line, "float") || strstr(line, "double") || strstr(line, "char")) {
        if (strchr(line, '(') && strchr(line, ')')) {
            (*func_count)++;
        }
    }
    
    // Check for variable declarations
    if (strstr(line, "=") && (strstr(line, "int") || strstr(line, "float") || strstr(line, "char") || strstr(line, "double"))) {
        (*var_count)++;
    }
    
    // Check for if statements
    if (strstr(line, "if") && strchr(line, '(') && strchr(line, ')')) {
        (*if_count)++;
    }
    
    // Check for for loops
    if (strstr(line, "for") && strchr(line, '(') && strchr(line, ')')) {
        (*for_count)++;
    }
}

void print_summary(int func_count, int var_count, int if_count, int for_count) {
    printf("Parsing Summary:\n");
    printf("Number of functions: %d\n", func_count);
    printf("Number of variable declarations: %d\n", var_count);
    printf("Number of if statements: %d\n", if_count);
    printf("Number of for loops: %d\n", for_count);
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <file_to_parse>\n", argv[0]);
        return EXIT_FAILURE;
    }

    FILE *file;
    char line[MAX_LINE_LENGTH];
    int func_count = 0, var_count = 0, if_count = 0, for_count = 0;

    file = fopen(argv[1], "r");
    if (!file) {
        perror("Could not open file");
        return EXIT_FAILURE;
    }

    while (fgets(line, sizeof(line), file)) {
        parse_line(line, &func_count, &var_count, &if_count, &for_count);
    }

    fclose(file);
    
    print_summary(func_count, var_count, if_count, for_count);

    return EXIT_SUCCESS;
}