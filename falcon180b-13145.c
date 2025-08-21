//Falcon-180B DATASET v1.0 Category: Metadata Extractor ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the structure of a metadata record
typedef struct {
    char *filename;
    int filesize;
    char *date_created;
    char *author;
    char *title;
} Metadata;

// Function to read metadata from a file
void read_metadata(Metadata *meta, FILE *fp) {
    char line[1024];
    char *key, *value;

    while (fgets(line, sizeof(line), fp)) {
        if ((key = strtok(line, ":"))!= NULL) {
            value = strtok(NULL, "\n");

            if (strcmp(key, "filename") == 0) {
                meta->filename = strdup(value);
            } else if (strcmp(key, "filesize") == 0) {
                meta->filesize = atoi(value);
            } else if (strcmp(key, "date_created") == 0) {
                meta->date_created = strdup(value);
            } else if (strcmp(key, "author") == 0) {
                meta->author = strdup(value);
            } else if (strcmp(key, "title") == 0) {
                meta->title = strdup(value);
            }
        }
    }
}

// Function to print metadata
void print_metadata(Metadata *meta) {
    printf("Filename: %s\n", meta->filename);
    printf("File size: %d bytes\n", meta->filesize);
    printf("Date created: %s\n", meta->date_created);
    printf("Author: %s\n", meta->author);
    printf("Title: %s\n", meta->title);
}

// Function to free metadata memory
void free_metadata(Metadata *meta) {
    free(meta->filename);
    free(meta->date_created);
    free(meta->author);
    free(meta->title);
}

// Main function
int main(int argc, char *argv[]) {
    Metadata meta;
    FILE *fp;

    // Check if the correct number of arguments are provided
    if (argc!= 2) {
        printf("Usage: %s <metadata file>\n", argv[0]);
        return 1;
    }

    // Open the metadata file
    fp = fopen(argv[1], "r");

    if (fp == NULL) {
        printf("Error: Could not open metadata file.\n");
        return 1;
    }

    // Read metadata from the file
    read_metadata(&meta, fp);

    // Print metadata
    printf("Metadata:\n");
    print_metadata(&meta);

    // Free metadata memory
    free_metadata(&meta);

    // Close the metadata file
    fclose(fp);

    return 0;
}