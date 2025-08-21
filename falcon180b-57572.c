//Falcon-180B DATASET v1.0 Category: Metadata Extractor ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// define a structure for metadata
typedef struct {
    char* title;
    char* author;
    char* date;
    char* genre;
} metadata;

// function to extract metadata from a file
metadata* extract_metadata(char* filename) {
    FILE* file = fopen(filename, "r");
    if (!file) {
        printf("Error opening file.\n");
        return NULL;
    }
    metadata* metadata = malloc(sizeof(metadata));
    char line[1024];
    while (fgets(line, sizeof(line), file)) {
        if (strstr(line, "Title:")!= NULL) {
            metadata->title = strdup(line + 7);
        } else if (strstr(line, "Author:")!= NULL) {
            metadata->author = strdup(line + 8);
        } else if (strstr(line, "Date:")!= NULL) {
            metadata->date = strdup(line + 6);
        } else if (strstr(line, "Genre:")!= NULL) {
            metadata->genre = strdup(line + 7);
        }
    }
    fclose(file);
    return metadata;
}

// function to print metadata
void print_metadata(metadata* metadata) {
    if (metadata == NULL) {
        printf("No metadata found.\n");
        return;
    }
    printf("Title: %s\n", metadata->title);
    printf("Author: %s\n", metadata->author);
    printf("Date: %s\n", metadata->date);
    printf("Genre: %s\n", metadata->genre);
}

// main function
int main(int argc, char** argv) {
    if (argc!= 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }
    metadata* metadata = extract_metadata(argv[1]);
    if (metadata!= NULL) {
        print_metadata(metadata);
    }
    free(metadata);
    return 0;
}