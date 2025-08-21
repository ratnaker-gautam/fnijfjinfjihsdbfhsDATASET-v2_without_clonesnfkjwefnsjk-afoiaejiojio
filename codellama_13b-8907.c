//Code Llama-13B DATASET v1.0 Category: Metadata Extractor ; Style: active
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_STR_LEN 256

// Structure to store metadata information
struct Metadata {
    char title[MAX_STR_LEN];
    char author[MAX_STR_LEN];
    char publisher[MAX_STR_LEN];
    char isbn[MAX_STR_LEN];
    char genre[MAX_STR_LEN];
    char description[MAX_STR_LEN];
};

// Function to extract metadata information from a file
void extractMetadata(struct Metadata *metadata, char *filename) {
    FILE *fp = fopen(filename, "r");
    if (fp == NULL) {
        perror("Error opening file");
        return;
    }

    char line[MAX_STR_LEN];
    while (fgets(line, sizeof(line), fp) != NULL) {
        char *token = strtok(line, ":");
        if (token == NULL) continue;

        if (strcmp(token, "Title") == 0) {
            strcpy(metadata->title, strtok(NULL, "\n"));
        } else if (strcmp(token, "Author") == 0) {
            strcpy(metadata->author, strtok(NULL, "\n"));
        } else if (strcmp(token, "Publisher") == 0) {
            strcpy(metadata->publisher, strtok(NULL, "\n"));
        } else if (strcmp(token, "ISBN") == 0) {
            strcpy(metadata->isbn, strtok(NULL, "\n"));
        } else if (strcmp(token, "Genre") == 0) {
            strcpy(metadata->genre, strtok(NULL, "\n"));
        } else if (strcmp(token, "Description") == 0) {
            strcpy(metadata->description, strtok(NULL, "\n"));
        }
    }

    fclose(fp);
}

int main() {
    // Example file to extract metadata from
    char *filename = "metadata.txt";

    // Create a new Metadata structure
    struct Metadata metadata;

    // Extract metadata from file
    extractMetadata(&metadata, filename);

    // Print metadata information
    printf("Title: %s\n", metadata.title);
    printf("Author: %s\n", metadata.author);
    printf("Publisher: %s\n", metadata.publisher);
    printf("ISBN: %s\n", metadata.isbn);
    printf("Genre: %s\n", metadata.genre);
    printf("Description: %s\n", metadata.description);

    return 0;
}