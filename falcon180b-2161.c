//Falcon-180B DATASET v1.0 Category: Metadata Extractor ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define a structure for metadata
typedef struct {
    char* title;
    char* author;
    char* date;
    char* description;
} Metadata;

// Function to extract metadata from a file
void extractMetadata(FILE* file, Metadata* metadata) {
    char line[1024];
    char* key;
    char* value;

    // Extract title
    key = "title";
    value = NULL;
    while (fgets(line, sizeof(line), file)!= NULL) {
        if (strstr(line, key)!= NULL) {
            value = strchr(line, ':') + 1;
            break;
        }
    }
    if (value!= NULL) {
        metadata->title = strdup(value);
    }

    // Extract author
    key = "author";
    value = NULL;
    while (fgets(line, sizeof(line), file)!= NULL) {
        if (strstr(line, key)!= NULL) {
            value = strchr(line, ':') + 1;
            break;
        }
    }
    if (value!= NULL) {
        metadata->author = strdup(value);
    }

    // Extract date
    key = "date";
    value = NULL;
    while (fgets(line, sizeof(line), file)!= NULL) {
        if (strstr(line, key)!= NULL) {
            value = strchr(line, ':') + 1;
            break;
        }
    }
    if (value!= NULL) {
        metadata->date = strdup(value);
    }

    // Extract description
    key = "description";
    value = NULL;
    while (fgets(line, sizeof(line), file)!= NULL) {
        if (strstr(line, key)!= NULL) {
            value = strchr(line, ':') + 1;
            break;
        }
    }
    if (value!= NULL) {
        metadata->description = strdup(value);
    }
}

// Function to print metadata
void printMetadata(Metadata* metadata) {
    printf("Title: %s\n", metadata->title);
    printf("Author: %s\n", metadata->author);
    printf("Date: %s\n", metadata->date);
    printf("Description: %s\n", metadata->description);
}

// Main function
int main(int argc, char* argv[]) {
    FILE* file;
    Metadata metadata;

    // Check if the correct number of arguments are provided
    if (argc!= 2) {
        printf("Usage: %s <file>\n", argv[0]);
        return 1;
    }

    // Open the file
    file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error opening file.\n");
        return 1;
    }

    // Extract metadata
    extractMetadata(file, &metadata);

    // Print metadata
    printMetadata(&metadata);

    // Close the file
    fclose(file);

    return 0;
}