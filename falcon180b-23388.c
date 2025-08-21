//Falcon-180B DATASET v1.0 Category: Metadata Extractor ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_SIZE 1024

// Function to extract metadata from a C source file
void extract_metadata(FILE *file, char *filename) {
    char line[MAX_LINE_SIZE];
    int num_functions = 0;
    int num_structs = 0;
    int num_enums = 0;

    // Read the file line by line
    while (fgets(line, MAX_LINE_SIZE, file)!= NULL) {
        // Look for function definitions
        if (strstr(line, "int main")!= NULL || strstr(line, "int __attribute__")!= NULL) {
            num_functions++;
        }
        // Look for struct definitions
        else if (strstr(line, "struct ")!= NULL) {
            num_structs++;
        }
        // Look for enum definitions
        else if (strstr(line, "enum ")!= NULL) {
            num_enums++;
        }
    }

    // Print the extracted metadata
    printf("Number of functions: %d\n", num_functions);
    printf("Number of structs: %d\n", num_structs);
    printf("Number of enums: %d\n", num_enums);
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        exit(1);
    }

    FILE *file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error opening file '%s'\n", argv[1]);
        exit(1);
    }

    char *filename = argv[1];
    extract_metadata(file, filename);

    fclose(file);
    return 0;
}