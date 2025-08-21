//Falcon-180B DATASET v1.0 Category: Metadata Extractor ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the structure of a metadata record
typedef struct {
    char* filename;
    int filesize;
    char* author;
    char* date;
} metadata_t;

// Function to extract metadata from a file
metadata_t extract_metadata(char* filename) {
    FILE* file = fopen(filename, "r");
    if (file == NULL) {
        return (metadata_t){NULL, -1, NULL, NULL};
    }
    char line[256];
    metadata_t metadata = {NULL, -1, NULL, NULL};
    while (fgets(line, sizeof(line), file)!= NULL) {
        if (strncmp(line, "Filename:", 8) == 0) {
            metadata.filename = strdup(&line[9]);
        } else if (strncmp(line, "File size:", 9) == 0) {
            metadata.filesize = atoi(&line[9]);
        } else if (strncmp(line, "Author:", 7) == 0) {
            metadata.author = strdup(&line[8]);
        } else if (strncmp(line, "Date:", 5) == 0) {
            metadata.date = strdup(&line[6]);
        }
    }
    fclose(file);
    return metadata;
}

// Function to print metadata
void print_metadata(metadata_t metadata) {
    if (metadata.filename!= NULL) {
        printf("Filename: %s\n", metadata.filename);
    } else {
        printf("Filename: Unknown\n");
    }
    printf("File size: %d bytes\n", metadata.filesize);
    if (metadata.author!= NULL) {
        printf("Author: %s\n", metadata.author);
    } else {
        printf("Author: Unknown\n");
    }
    if (metadata.date!= NULL) {
        printf("Date: %s\n", metadata.date);
    } else {
        printf("Date: Unknown\n");
    }
}

// Function to free metadata
void free_metadata(metadata_t metadata) {
    free(metadata.filename);
    free(metadata.author);
    free(metadata.date);
}

// Main function
int main() {
    char* filename = "example.txt";
    metadata_t metadata = extract_metadata(filename);
    print_metadata(metadata);
    free_metadata(metadata);
    return 0;
}