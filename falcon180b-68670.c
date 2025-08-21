//Falcon-180B DATASET v1.0 Category: Metadata Extractor ; Style: surprised
#include <stdio.h>
#include <stdlib.h>

// Define metadata structure
typedef struct {
    char *filename;
    int filesize;
    char *mimetype;
    char *author;
    char *title;
} Metadata;

// Function to extract metadata from a file
Metadata extract_metadata(char *filename) {
    FILE *file;
    Metadata metadata = {0};

    file = fopen(filename, "r");
    if (file == NULL) {
        printf("Error: Could not open file.\n");
        exit(1);
    }

    fseek(file, 0, SEEK_END);
    metadata.filesize = ftell(file);
    rewind(file);

    char buffer[1024];
    while (fgets(buffer, sizeof(buffer), file)!= NULL) {
        if (strstr(buffer, "Content-Type:")!= NULL) {
            char *content_type = strtok(buffer, ":");
            metadata.mimetype = strdup(content_type);
        } else if (strstr(buffer, "Author:")!= NULL) {
            char *author = strtok(buffer, ":");
            metadata.author = strdup(author);
        } else if (strstr(buffer, "Title:")!= NULL) {
            char *title = strtok(buffer, ":");
            metadata.title = strdup(title);
        }
    }

    fclose(file);
    metadata.filename = strdup(filename);

    return metadata;
}

// Function to print metadata
void print_metadata(Metadata metadata) {
    printf("Filename: %s\n", metadata.filename);
    printf("File Size: %d bytes\n", metadata.filesize);
    printf("MIME Type: %s\n", metadata.mimetype);
    printf("Author: %s\n", metadata.author);
    printf("Title: %s\n", metadata.title);
}

// Main function
int main(int argc, char *argv[]) {
    if (argc!= 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        exit(1);
    }

    Metadata metadata = extract_metadata(argv[1]);
    print_metadata(metadata);

    free(metadata.filename);
    free(metadata.mimetype);
    free(metadata.author);
    free(metadata.title);

    return 0;
}