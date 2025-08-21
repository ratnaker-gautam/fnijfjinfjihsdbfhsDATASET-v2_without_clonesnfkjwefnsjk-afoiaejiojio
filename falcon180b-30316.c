//Falcon-180B DATASET v1.0 Category: Metadata Extractor ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_SIZE 1024

typedef struct {
    char *name;
    int line_num;
} Variable;

Variable *variables = NULL;
int num_variables = 0;

void add_variable(char *name, int line_num) {
    Variable *new_var = (Variable *)malloc(sizeof(Variable));
    new_var->name = strdup(name);
    new_var->line_num = line_num;
    variables = realloc(variables, sizeof(Variable) * ++num_variables);
    variables[num_variables - 1] = *new_var;
}

void print_variables() {
    printf("Variables:\n");
    for (int i = 0; i < num_variables; i++) {
        printf("%s (%d)\n", variables[i].name, variables[i].line_num);
    }
}

int main(int argc, char *argv[]) {
    FILE *file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error: could not open file.\n");
        return 1;
    }

    char line[MAX_LINE_SIZE];
    int line_num = 1;

    while (fgets(line, MAX_LINE_SIZE, file)!= NULL) {
        char *token = strtok(line, " \t\r\n");
        while (token!= NULL) {
            if (strcmp(token, "int") == 0 || strcmp(token, "float") == 0 || strcmp(token, "double") == 0 || strcmp(token, "char") == 0 || strcmp(token, "bool") == 0) {
                add_variable(token, line_num);
            }
            token = strtok(NULL, " \t\r\n");
        }
        line_num++;
    }

    fclose(file);
    print_variables();

    return 0;
}