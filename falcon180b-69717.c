//Falcon-180B DATASET v1.0 Category: Metadata Extractor ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// Function to extract metadata from a C file
void extract_metadata(FILE *file, char *filename) {
    char line[1024];
    char *token;
    int linenum = 0;

    // Extract filename and line numbers
    printf("Filename: %s\n", filename);
    while (fgets(line, sizeof(line), file)!= NULL) {
        linenum++;
        printf("%d: %s", linenum, line);
    }

    // Extract function names and parameters
    rewind(file);
    while (fgets(line, sizeof(line), file)!= NULL) {
        linenum++;
        if (line[0] == '#' || line[0] == '\n')
            continue;
        token = strtok(line, " \t\r\n()");
        while (token!= NULL) {
            if (isalpha(token[0])) {
                printf("Function: %s\n", token);
            } else if (isdigit(token[0])) {
                printf("Parameter: %s\n", token);
            }
            token = strtok(NULL, " \t\r\n()");
        }
    }
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }
    FILE *file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error opening file: %s\n", argv[1]);
        return 1;
    }
    extract_metadata(file, argv[1]);
    fclose(file);
    return 0;
}