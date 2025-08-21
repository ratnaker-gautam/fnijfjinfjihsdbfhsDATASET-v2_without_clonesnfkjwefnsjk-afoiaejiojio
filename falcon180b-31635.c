//Falcon-180B DATASET v1.0 Category: Log analysis ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_NUM_VARIABLES 100

typedef struct {
    char name[MAX_LINE_LENGTH];
    int value;
} Variable;

int main(int argc, char *argv[]) {
    FILE *input_file = fopen("input.log", "r");
    if (input_file == NULL) {
        printf("Error: could not open input file.\n");
        return 1;
    }

    int num_variables = 0;
    Variable *variables = (Variable *)malloc(MAX_NUM_VARIABLES * sizeof(Variable));

    char line[MAX_LINE_LENGTH];
    while (fgets(line, MAX_LINE_LENGTH, input_file)!= NULL) {
        char *token = strtok(line, " \t\n\r\f\v");
        while (token!= NULL) {
            int variable_index = -1;
            for (int i = 0; i < num_variables; i++) {
                if (strcmp(token, variables[i].name) == 0) {
                    variable_index = i;
                    break;
                }
            }

            if (variable_index == -1) {
                if (num_variables >= MAX_NUM_VARIABLES) {
                    printf("Error: too many variables.\n");
                    return 1;
                }

                strcpy(variables[num_variables].name, token);
                variables[num_variables].value = 0;
                num_variables++;
            }

            variables[variable_index].value++;

            token = strtok(NULL, " \t\n\r\f\v");
        }
    }

    fclose(input_file);

    printf("Variable\t\tValue\n");
    for (int i = 0; i < num_variables; i++) {
        printf("%s\t\t%d\n", variables[i].name, variables[i].value);
    }

    free(variables);
    return 0;
}