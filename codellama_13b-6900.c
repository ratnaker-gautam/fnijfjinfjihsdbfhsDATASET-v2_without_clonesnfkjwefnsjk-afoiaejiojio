//Code Llama-13B DATASET v1.0 Category: Metadata Extractor ; Style: interoperable
// Metadata Extractor Example Program
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// Define metadata structure
typedef struct {
    char title[100];
    char author[50];
    char publisher[50];
    int year;
    char isbn[13];
} Metadata;

// Define metadata extractor function
void extractMetadata(char* filepath, Metadata* metadata) {
    FILE* fp = fopen(filepath, "r");
    if (fp == NULL) {
        printf("Error opening file: %s\n", filepath);
        return;
    }

    char line[100];
    while (fgets(line, sizeof(line), fp) != NULL) {
        if (strstr(line, "Title:") != NULL) {
            sscanf(line, "Title: %s", metadata->title);
        } else if (strstr(line, "Author:") != NULL) {
            sscanf(line, "Author: %s", metadata->author);
        } else if (strstr(line, "Publisher:") != NULL) {
            sscanf(line, "Publisher: %s", metadata->publisher);
        } else if (strstr(line, "Year:") != NULL) {
            sscanf(line, "Year: %d", &metadata->year);
        } else if (strstr(line, "ISBN:") != NULL) {
            sscanf(line, "ISBN: %s", metadata->isbn);
        }
    }

    fclose(fp);
}

// Define metadata display function
void displayMetadata(Metadata metadata) {
    printf("Title: %s\n", metadata.title);
    printf("Author: %s\n", metadata.author);
    printf("Publisher: %s\n", metadata.publisher);
    printf("Year: %d\n", metadata.year);
    printf("ISBN: %s\n", metadata.isbn);
}

int main(int argc, char* argv[]) {
    // Check for correct number of arguments
    if (argc != 2) {
        printf("Usage: %s <filepath>\n", argv[0]);
        return 1;
    }

    // Extract metadata from file
    Metadata metadata;
    extractMetadata(argv[1], &metadata);

    // Display metadata
    displayMetadata(metadata);

    return 0;
}