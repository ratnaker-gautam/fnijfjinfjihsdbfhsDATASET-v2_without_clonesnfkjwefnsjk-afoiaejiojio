//GPT-4o-mini DATASET v1.0 Category: Metadata Extractor ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 512
#define MAX_FUNCTIONS 100
#define MAX_COMMENTS 100
#define MAX_VARIABLES 100

typedef struct {
    char name[MAX_LINE_LENGTH];
} Function;

typedef struct {
    char text[MAX_LINE_LENGTH];
} Comment;

typedef struct {
    char name[MAX_LINE_LENGTH];
} Variable;

Function functions[MAX_FUNCTIONS];
Comment comments[MAX_COMMENTS];
Variable variables[MAX_VARIABLES];

int function_count = 0;
int comment_count = 0;
int variable_count = 0;

void process_line(char *line) {
    // Trim spaces
    char *ptr = line;
    while (isspace((unsigned char)*ptr)) ptr++;

    // Check if the line contains a function declaration
    if (strstr(ptr, "void ") == ptr || strstr(ptr, "int ") == ptr ||
        strstr(ptr, "char ") == ptr || strstr(ptr, "float ") == ptr ||
        strstr(ptr, "double ") == ptr) {
        char *func_name = strtok(ptr + strlen(strtok(ptr, " ")), " (");
        if (func_name && function_count < MAX_FUNCTIONS) {
            strcpy(functions[function_count++].name, func_name);
        }
    }

    // Check for comments
    if (strstr(ptr, "//") != NULL) {
        char *comment_start = strstr(ptr, "//");
        if (comment_count < MAX_COMMENTS) {
            strcpy(comments[comment_count++].text, comment_start);
        }
    }

    // Check for variable definitions (basic)
    char *var_declaration = strstr(ptr, "=");
    if (var_declaration != NULL) {
        char *var_type = strtok(ptr, " ");
        char *var_name = strtok(NULL, " =");
        if (var_name && variable_count < MAX_VARIABLES) {
            strcpy(variables[variable_count++].name, var_name);
        }
    }
}

void print_metadata() {
    printf("Functions (%d):\n", function_count);
    for (int i = 0; i < function_count; i++) {
        printf("  - %s\n", functions[i].name);
    }

    printf("\nComments (%d):\n", comment_count);
    for (int i = 0; i < comment_count; i++) {
        printf("  - %s\n", comments[i].text);
    }

    printf("\nVariables (%d):\n", variable_count);
    for (int i = 0; i < variable_count; i++) {
        printf("  - %s\n", variables[i].name);
    }
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <source_code_file.c>\n", argv[0]);
        return EXIT_FAILURE;
    }

    FILE *file = fopen(argv[1], "r");
    if (!file) {
        perror("Error opening file");
        return EXIT_FAILURE;
    }

    char line[MAX_LINE_LENGTH];
    while (fgets(line, sizeof(line), file)) {
        process_line(line);
    }

    fclose(file);
    
    print_metadata();
    
    return EXIT_SUCCESS;
}