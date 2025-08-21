//Falcon-180B DATASET v1.0 Category: Metadata Extractor ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

// Function to check if a string is a valid identifier
bool is_valid_identifier(char* str) {
    int len = strlen(str);
    if (len == 0) {
        return false;
    }
    if (!isalpha(str[0])) {
        return false;
    }
    for (int i = 1; i < len; i++) {
        if (!isalnum(str[i])) {
            return false;
        }
    }
    return true;
}

// Function to extract metadata from a C file
void extract_metadata(FILE* fp, char* filename) {
    char line[1024];
    char* token;
    int line_num = 0;
    while (fgets(line, sizeof(line), fp)!= NULL) {
        line_num++;
        // Check for #include directives
        if (strncmp(line, "#include", 8) == 0) {
            token = strtok(line, " \t\r\n");
            while (token!= NULL) {
                if (is_valid_identifier(token)) {
                    printf("%s:%d: included file: %s\n", filename, line_num, token);
                }
                token = strtok(NULL, " \t\r\n");
            }
        }
        // Check for function declarations
        else if (strncmp(line, "int", 3) == 0) {
            token = strtok(line, " \t\r\n");
            while (token!= NULL) {
                if (is_valid_identifier(token)) {
                    printf("%s:%d: function declaration: %s\n", filename, line_num, token);
                }
                token = strtok(NULL, " \t\r\n");
            }
        }
    }
}

int main(int argc, char** argv) {
    if (argc!= 3) {
        printf("Usage: %s <filename> <output>\n", argv[0]);
        return 1;
    }
    FILE* fp = fopen(argv[1], "r");
    if (fp == NULL) {
        printf("Error: could not open file '%s'\n", argv[1]);
        return 1;
    }
    char* output_filename = argv[2];
    FILE* ofp = fopen(output_filename, "w");
    if (ofp == NULL) {
        printf("Error: could not open output file '%s'\n", output_filename);
        fclose(fp);
        return 1;
    }
    extract_metadata(fp, argv[1]);
    fclose(fp);
    fclose(ofp);
    return 0;
}