//Falcon-180B DATASET v1.0 Category: Metadata Extractor ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_FILE_SIZE 1024

// Struct to store metadata
typedef struct {
    char *file_name;
    char *author;
    char *date_created;
    char *date_modified;
} metadata_t;

// Function to extract metadata from a given file
metadata_t extract_metadata(FILE *file) {
    metadata_t metadata;
    char line[MAX_FILE_SIZE];
    char *keyword = "Author: ";
    char *keyword2 = "Created: ";
    char *keyword3 = "Modified: ";
    char *delimiter = " \t\n\r";
    char *token;

    // Initialize metadata with default values
    metadata.file_name = "unknown_file.txt";
    metadata.author = "unknown_author";
    metadata.date_created = "unknown_date_created";
    metadata.date_modified = "unknown_date_modified";

    // Read file line by line
    while (fgets(line, MAX_FILE_SIZE, file)!= NULL) {
        // Check for Author keyword
        if ((token = strtok(line, delimiter))!= NULL && strstr(token, keyword)!= NULL) {
            token = strtok(NULL, delimiter);
            metadata.author = strdup(token);
        }
        // Check for Created keyword
        else if ((token = strtok(line, delimiter))!= NULL && strstr(token, keyword2)!= NULL) {
            token = strtok(NULL, delimiter);
            metadata.date_created = strdup(token);
        }
        // Check for Modified keyword
        else if ((token = strtok(line, delimiter))!= NULL && strstr(token, keyword3)!= NULL) {
            token = strtok(NULL, delimiter);
            metadata.date_modified = strdup(token);
        }
    }

    return metadata;
}

int main() {
    FILE *file;
    metadata_t metadata;

    // Open file for reading
    file = fopen("example_file.txt", "r");
    if (file == NULL) {
        printf("Error: File not found or could not be opened.\n");
        exit(1);
    }

    // Extract metadata from file
    metadata = extract_metadata(file);

    // Print extracted metadata
    printf("File Name: %s\n", metadata.file_name);
    printf("Author: %s\n", metadata.author);
    printf("Date Created: %s\n", metadata.date_created);
    printf("Date Modified: %s\n", metadata.date_modified);

    // Close file
    fclose(file);

    return 0;
}