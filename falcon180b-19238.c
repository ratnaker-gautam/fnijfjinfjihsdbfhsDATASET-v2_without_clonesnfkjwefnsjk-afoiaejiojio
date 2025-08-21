//Falcon-180B DATASET v1.0 Category: Metadata Extractor ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_VARIABLES 100
#define MAX_VARIABLE_NAME_LENGTH 100
#define MAX_VARIABLE_VALUE_LENGTH 1000

typedef struct {
    char name[MAX_VARIABLE_NAME_LENGTH];
    char value[MAX_VARIABLE_VALUE_LENGTH];
} Variable;

void addVariable(Variable* variables, int numVariables, char* name, char* value) {
    if (numVariables >= MAX_VARIABLES) {
        printf("Error: Maximum number of variables (%d) reached.\n", MAX_VARIABLES);
        exit(1);
    }

    strncpy(variables[numVariables].name, name, MAX_VARIABLE_NAME_LENGTH);
    strncpy(variables[numVariables].value, value, MAX_VARIABLE_VALUE_LENGTH);

    numVariables++;
}

int main(int argc, char** argv) {
    if (argc < 3) {
        printf("Usage: %s <metadata_file> <output_file>\n", argv[0]);
        exit(1);
    }

    FILE* metadataFile = fopen(argv[1], "r");
    if (metadataFile == NULL) {
        printf("Error: Could not open metadata file.\n");
        exit(1);
    }

    FILE* outputFile = fopen(argv[2], "w");
    if (outputFile == NULL) {
        printf("Error: Could not open output file.\n");
        fclose(metadataFile);
        exit(1);
    }

    int numVariables = 0;
    Variable variables[MAX_VARIABLES];

    char line[MAX_VARIABLE_VALUE_LENGTH];
    while (fgets(line, sizeof(line), metadataFile)!= NULL) {
        char* token = strtok(line, ":");
        if (token == NULL) {
            continue;
        }

        char* name = strtok(NULL, ":");
        if (name == NULL) {
            continue;
        }

        char* value = strtok(NULL, "\n");
        if (value == NULL) {
            continue;
        }

        addVariable(variables, numVariables, name, value);
    }

    fprintf(outputFile, "{\n");
    for (int i = 0; i < numVariables; i++) {
        fprintf(outputFile, "    \"%s\": \"%s\"", variables[i].name, variables[i].value);

        if (i < numVariables - 1) {
            fprintf(outputFile, ",");
        }

        fprintf(outputFile, "\n");
    }
    fprintf(outputFile, "}\n");

    fclose(metadataFile);
    fclose(outputFile);

    return 0;
}