//GPT-4o-mini DATASET v1.0 Category: Metadata Extractor ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_LINES 1000
#define MAX_LINE_LENGTH 256

// Function to trim whitespaces from a string
char* trim_whitespace(char* str) {
    char *end;
    while (isspace(*str)) str++;
    if(*str == 0) return str;
    end = str + strlen(str) - 1;
    while(end > str && isspace(*end)) end--;
    *(end + 1) = 0;
    return str;
}

// Function to extract comments and metadata from a file
void extract_metadata(const char* filename) {
    FILE* file = fopen(filename, "r");
    if (!file) {
        printf("Could not open file: %s\n", filename);
        return;
    }

    char* lines[MAX_LINES];
    char line[MAX_LINE_LENGTH];
    int line_count = 0;

    // Read each line of the file
    while (fgets(line, sizeof(line), file) && line_count < MAX_LINES) {
        lines[line_count] = strdup(line);
        line_count++;
    }
    fclose(file);

    printf("=== Metadata Extractor ===\n");
    printf("File: %s\n", filename);
    printf("=========================\n");

    // Process lines for comments and metadata
    for (int i = 0; i < line_count; i++) {
        char* trimmed_line = trim_whitespace(lines[i]);
        
        // Check for C-style single-line comments
        if (strstr(trimmed_line, "//") != NULL) {
            printf("Single-Line Comment: %s\n", trimmed_line);
        }
        
        // Check for C-style multi-line comments
        if (strstr(trimmed_line, "/*") != NULL) {
            while (strstr(trimmed_line, "*/") == NULL && i < line_count) {
                printf("Multi-Line Comment: %s\n", trimmed_line);
                i++;
                if (i < line_count) {
                    trimmed_line = trim_whitespace(lines[i]);
                }
            }
            if (i < line_count) {
                printf("Multi-Line Comment: %s\n", trimmed_line);
            }
        }

        // Look for Author and Version metadata
        if (strstr(trimmed_line, "Author:") != NULL || strstr(trimmed_line, "Version:") != NULL) {
            printf("Metadata Found: %s\n", trimmed_line);
        }
    }

    // Free allocated memory
    for (int i = 0; i < line_count; i++) {
        free(lines[i]);
    }
}

// Main function to run the metadata extractor
int main(int argc, char* argv[]) {
    if (argc < 2) {
        printf("Usage: %s <source_file.c>\n", argv[0]);
        return EXIT_FAILURE;
    }

    // Extract metadata from the provided file
    extract_metadata(argv[1]);
    return EXIT_SUCCESS;
}