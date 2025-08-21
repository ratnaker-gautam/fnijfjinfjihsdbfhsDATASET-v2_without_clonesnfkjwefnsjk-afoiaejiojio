//Falcon-180B DATASET v1.0 Category: Metadata Extractor ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024

// Function to extract metadata from a C program
void extract_metadata(FILE *file) {
    char line[MAX_LINE_LENGTH];
    int line_number = 1;
    int num_functions = 0;
    int num_variables = 0;
    int num_constants = 0;

    // Loop through each line in the file
    while (fgets(line, MAX_LINE_LENGTH, file)!= NULL) {
        line_number++;

        // Extract function definitions
        if (strstr(line, "int") == line || strstr(line, "float") == line || strstr(line, "double") == line || strstr(line, "char") == line) {
            num_functions++;
        }

        // Extract variable definitions
        if (strstr(line, "=")!= NULL) {
            num_variables++;
        }

        // Extract constant definitions
        if (strstr(line, "#define")!= NULL) {
            num_constants++;
        }
    }

    // Print the metadata extracted from the program
    printf("Line number: %d\n", line_number);
    printf("Number of functions: %d\n", num_functions);
    printf("Number of variables: %d\n", num_variables);
    printf("Number of constants: %d\n", num_constants);
}

int main(int argc, char *argv[]) {
    FILE *file = fopen(argv[1], "r");

    if (file == NULL) {
        printf("Error: Could not open file.\n");
        exit(1);
    }

    extract_metadata(file);

    fclose(file);
    return 0;
}