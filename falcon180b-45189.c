//Falcon-180B DATASET v1.0 Category: Metadata Extractor ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_SIZE 1000

// Function to remove leading and trailing whitespace from a string
void trim(char* str) {
    int i, j;
    for (i = 0; i < strlen(str); i++) {
        if (!isspace(str[i])) {
            break;
        }
    }
    for (j = strlen(str) - 1; j >= i; j--) {
        if (!isspace(str[j])) {
            break;
        }
    }
    str[j+1] = '\0';
    for (int k = i; k <= j; k++) {
        str[k] = tolower(str[k]);
    }
}

// Function to print usage instructions
void print_usage(char* program_name) {
    printf("Usage: %s <filename>\n", program_name);
}

// Function to extract metadata from a C source file
void extract_metadata(FILE* file) {
    char line[MAX_LINE_SIZE];
    char* keyword = "/*";
    size_t keyword_len = strlen(keyword);
    while (fgets(line, MAX_LINE_SIZE, file)!= NULL) {
        trim(line);
        if (strncmp(line, keyword, keyword_len) == 0) {
            printf("Comment: %s\n", &line[keyword_len]);
        } else if (strstr(line, "#include")!= NULL) {
            char* include_file = strtok(line, " \t\n\r\f\v");
            printf("Include file: %s\n", include_file);
        } else if (strstr(line, "#define")!= NULL) {
            char* define_name = strtok(line, " \t\n\r\f\v");
            printf("Macro definition: %s\n", define_name);
        }
    }
}

int main(int argc, char* argv[]) {
    if (argc!= 2) {
        print_usage(argv[0]);
        return 1;
    }
    FILE* file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error: Could not open file '%s'\n", argv[1]);
        return 1;
    }
    extract_metadata(file);
    fclose(file);
    return 0;
}