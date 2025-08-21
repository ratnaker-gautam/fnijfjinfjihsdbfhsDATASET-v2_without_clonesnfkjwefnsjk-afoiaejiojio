//GPT-4o-mini DATASET v1.0 Category: Metadata Extractor ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 256
#define MAX_METADATA_LENGTH 128

typedef struct {
    char author[MAX_METADATA_LENGTH];
    char date[MAX_METADATA_LENGTH];
    char description[MAX_METADATA_LENGTH];
    int lines_of_code;
} Metadata;

void initialize_metadata(Metadata *metadata) {
    strncpy(metadata->author, "Unknown", MAX_METADATA_LENGTH);
    strncpy(metadata->date, "N/A", MAX_METADATA_LENGTH);
    strncpy(metadata->description, "No description", MAX_METADATA_LENGTH);
    metadata->lines_of_code = 0;
}

void extract_metadata(const char *filename, Metadata *metadata) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Unable to open file");
        return;
    }
    
    char line[MAX_LINE_LENGTH];
    
    while (fgets(line, sizeof(line), file)) {
        metadata->lines_of_code++; // Counting lines of code

        // Simple parsing for author's metadata
        if (strstr(line, "Author:") != NULL) {
            sscanf(line, "Author: %[^\n]", metadata->author);
        }
        
        // Simple parsing for date's metadata
        else if (strstr(line, "Date:") != NULL) {
            sscanf(line, "Date: %[^\n]", metadata->date);
        }
        
        // Simple parsing for description's metadata
        else if (strstr(line, "Description:") != NULL) {
            sscanf(line, "Description: %[^\n]", metadata->description);
        }
    }

    fclose(file);
}

void display_metadata(const Metadata *metadata) {
    printf("----- Metadata Summary -----\n");
    printf("Author: %s\n", metadata->author);
    printf("Date: %s\n", metadata->date);
    printf("Description: %s\n", metadata->description);
    printf("Lines of Code: %d\n", metadata->lines_of_code);
    printf("----------------------------\n");
}

int main(int argc, char **argv) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <source_file>\n", argv[0]);
        return EXIT_FAILURE;
    }

    Metadata metadata;
    initialize_metadata(&metadata);
    extract_metadata(argv[1], &metadata);
    display_metadata(&metadata);

    return EXIT_SUCCESS;
}