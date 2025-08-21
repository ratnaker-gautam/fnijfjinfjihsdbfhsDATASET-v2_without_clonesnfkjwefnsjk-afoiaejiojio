//GEMINI-pro DATASET v1.0 Category: Metadata Extractor ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// Metadata extractor function
void extract_metadata(char *filename) {
    char string[1024];
        
    // Open the file
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        fprintf(stderr, "Error opening file: %s\n", filename);
        return;
    }
    
    // Read the file into a string
    while (fgets(string, 1024, file) != NULL) {

        // Extract the metadata
        char *title = strstr(string, "<title>");
        if (title != NULL) {
            title += strlen("<title>");
            char *end = strstr(title, "</title>");
            if (end != NULL) {
                *end = '\0';
                printf("Title: %s\n", title);
            }
        }
        
        char *author = strstr(string, "<author>");
        if (author != NULL) {
            author += strlen("<author>");
            char *end = strstr(author, "</author>");
            if (end != NULL) {
                *end = '\0';
                printf("Author: %s\n", author);
            }
        }
        
        char *keywords = strstr(string, "<keywords>");
        if (keywords != NULL) {
            keywords += strlen("<keywords>");
            char *end = strstr(keywords, "</keywords>");
            if (end != NULL) {
                *end = '\0';
                printf("Keywords: %s\n", keywords);
            }
        }
        
        char *description = strstr(string, "<description>");
        if (description != NULL) {
            description += strlen("<description>");
            char *end = strstr(description, "</description>");
            if (end != NULL) {
                *end = '\0';
                printf("Description: %s\n", description);
            }
        }
    }

    // Close the file
    fclose(file);
}

// Main function
int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s filename\n", argv[0]);
        return 1;
    }

    // Extract the metadata from the file
    extract_metadata(argv[1]);

    return 0;
}