//Falcon-180B DATASET v1.0 Category: Metadata Extractor ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 256
#define MAX_WORD_LENGTH 32

typedef struct {
    char *name;
    int line_number;
    int column_number;
    int length;
} Variable;

int main(int argc, char *argv[]) {
    FILE *fp;
    char line[MAX_LINE_LENGTH];
    char word[MAX_WORD_LENGTH];
    char *token;
    int line_number = 0;
    int column_number = 0;
    int length = 0;
    int num_variables = 0;
    Variable *variables = NULL;

    if (argc!= 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    fp = fopen(argv[1], "r");
    if (fp == NULL) {
        printf("Error: could not open file '%s'.\n", argv[1]);
        return 1;
    }

    while (fgets(line, MAX_LINE_LENGTH, fp)!= NULL) {
        line_number++;
        column_number = 0;
        token = strtok(line, " \t\n");
        while (token!= NULL) {
            if (isalpha(token[0])) {
                length = strlen(token);
                if (length > MAX_WORD_LENGTH) {
                    printf("Warning: variable name '%s' is too long.\n", token);
                } else {
                    variables = realloc(variables, sizeof(Variable) * ++num_variables);
                    variables[num_variables - 1].name = strdup(token);
                    variables[num_variables - 1].line_number = line_number;
                    variables[num_variables - 1].column_number = column_number;
                    variables[num_variables - 1].length = length;
                }
            }
            column_number += length;
            token = strtok(NULL, " \t\n");
        }
    }

    fclose(fp);

    printf("Number of variables: %d\n", num_variables);
    for (int i = 0; i < num_variables; i++) {
        printf("Variable %d: %s\n", i + 1, variables[i].name);
        printf("  Line number: %d\n", variables[i].line_number);
        printf("  Column number: %d\n", variables[i].column_number);
        printf("  Length: %d\n\n", variables[i].length);
    }

    free(variables);
    return 0;
}