//Falcon-180B DATASET v1.0 Category: Metadata Extractor ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_VARIABLES 100

typedef struct {
    char *name;
    char *value;
} Variable;

int main(int argc, char *argv[]) {
    FILE *input_file;
    char line[1024];
    char *token;
    Variable variables[MAX_VARIABLES];
    int num_variables = 0;

    // Open input file
    input_file = fopen(argv[1], "r");
    if (input_file == NULL) {
        printf("Error: could not open input file.\n");
        exit(1);
    }

    // Read in variables
    while (fgets(line, sizeof(line), input_file)!= NULL) {
        token = strtok(line, " \t\n\r\f\v");
        while (token!= NULL) {
            if (strcasecmp(token, "VAR") == 0) {
                if (num_variables >= MAX_VARIABLES) {
                    printf("Error: too many variables.\n");
                    exit(1);
                }
                variables[num_variables].name = strdup(token);
                variables[num_variables].value = NULL;
                num_variables++;
            } else if (strcasecmp(token, "VALUE") == 0) {
                if (num_variables == 0) {
                    printf("Error: VAR must come before VALUE.\n");
                    exit(1);
                }
                variables[num_variables - 1].value = strdup(token);
            } else {
                printf("Warning: unknown token '%s'.\n", token);
            }
            token = strtok(NULL, " \t\n\r\f\v");
        }
    }

    // Print out variables
    for (int i = 0; i < num_variables; i++) {
        printf("VAR %s = %s\n", variables[i].name, variables[i].value);
    }

    // Close input file
    fclose(input_file);

    return 0;
}