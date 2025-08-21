//Falcon-180B DATASET v1.0 Category: Metadata Extractor ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>

// Define a struct for the metadata
typedef struct {
    char *filename;
    int filesize;
    char *author;
    char *date;
} metadata_t;

// Function to extract metadata from a file
metadata_t *extract_metadata(char *filename) {
    FILE *fp;
    char line[1024];
    metadata_t *metadata = NULL;

    // Open the file
    fp = fopen(filename, "r");
    if (fp == NULL) {
        printf("Error: could not open file '%s'\n", filename);
        return NULL;
    }

    // Read the metadata from the file
    while (fgets(line, sizeof(line), fp)!= NULL) {
        if (strstr(line, "filename:")!= NULL) {
            metadata = malloc(sizeof(metadata_t));
            metadata->filename = strdup(line + strlen("filename:"));
        } else if (strstr(line, "filesize:")!= NULL) {
            metadata->filesize = atoi(line + strlen("filesize:"));
        } else if (strstr(line, "author:")!= NULL) {
            metadata->author = strdup(line + strlen("author:"));
        } else if (strstr(line, "date:")!= NULL) {
            metadata->date = strdup(line + strlen("date:"));
        }
    }

    // Close the file
    fclose(fp);

    return metadata;
}

// Function to print the metadata
void print_metadata(metadata_t *metadata) {
    if (metadata == NULL) {
        printf("No metadata found\n");
        return;
    }

    printf("Filename: %s\n", metadata->filename);
    printf("Filesize: %d bytes\n", metadata->filesize);
    printf("Author: %s\n", metadata->author);
    printf("Date: %s\n", metadata->date);
}

// Main function
int main(int argc, char **argv) {
    if (argc!= 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    metadata_t *metadata = extract_metadata(argv[1]);
    if (metadata!= NULL) {
        print_metadata(metadata);
        free(metadata->filename);
        free(metadata->author);
        free(metadata->date);
        free(metadata);
    }

    return 0;
}