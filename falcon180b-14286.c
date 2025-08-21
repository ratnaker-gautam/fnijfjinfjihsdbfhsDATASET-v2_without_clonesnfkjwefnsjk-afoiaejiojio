//Falcon-180B DATASET v1.0 Category: Metadata Extractor ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024

// Function to extract metadata from a C file
void extract_metadata(FILE *file) {
    char line[MAX_LINE_LENGTH];
    char *filename = NULL;
    char *author_name = NULL;
    char *date_modified = NULL;
    int line_number = 0;

    // Read file line by line
    while (fgets(line, MAX_LINE_LENGTH, file)!= NULL) {
        line_number++;

        // Check for filename
        if (strstr(line, "#include ") == line) {
            char *filename_start = strstr(line, "\"") + 1;
            char *filename_end = strchr(filename_start, "\"");
            *filename_end = '\0';
            filename = strdup(filename_start);
        }

        // Check for author name
        if (strstr(line, "/*") == line) {
            char *author_start = strstr(line, "Author: ") + strlen("Author: ");
            char *author_end = strchr(author_start, "\n");
            *author_end = '\0';
            author_name = strdup(author_start);
        }

        // Check for date modified
        if (strstr(line, "/*") == line) {
            char *date_start = strstr(line, "Date: ") + strlen("Date: ");
            char *date_end = strchr(date_start, "\n");
            *date_end = '\0';
            date_modified = strdup(date_start);
        }
    }

    // Print extracted metadata
    if (filename!= NULL) {
        printf("Filename: %s\n", filename);
    }
    if (author_name!= NULL) {
        printf("Author: %s\n", author_name);
    }
    if (date_modified!= NULL) {
        printf("Date modified: %s\n", date_modified);
    }
}

int main(int argc, char *argv[]) {
    if (argc!= 2) {
        printf("Usage: %s <C file>\n", argv[0]);
        return 1;
    }

    FILE *file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error: Could not open file.\n");
        return 1;
    }

    extract_metadata(file);

    fclose(file);
    return 0;
}