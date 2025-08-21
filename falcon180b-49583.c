//Falcon-180B DATASET v1.0 Category: Metadata Extractor ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024

// Function to extract metadata from a file
void extract_metadata(const char* filename, char* artist, char* album, char* title) {
    FILE* file;
    char line[MAX_LINE_LENGTH];
    char* token;

    // Open file for reading
    file = fopen(filename, "r");
    if (file == NULL) {
        printf("Error: could not open file %s\n", filename);
        exit(1);
    }

    // Look for metadata tags
    while (fgets(line, MAX_LINE_LENGTH, file)!= NULL) {
        token = strtok(line, ":");
        if (token!= NULL && strcmp(token, "ARTIST") == 0) {
            token = strtok(NULL, ":");
            if (token!= NULL) {
                strcpy(artist, token);
            }
        } else if (token!= NULL && strcmp(token, "ALBUM") == 0) {
            token = strtok(NULL, ":");
            if (token!= NULL) {
                strcpy(album, token);
            }
        } else if (token!= NULL && strcmp(token, "TITLE") == 0) {
            token = strtok(NULL, ":");
            if (token!= NULL) {
                strcpy(title, token);
            }
        }
    }

    // Close file
    fclose(file);
}

int main(int argc, char* argv[]) {
    char artist[MAX_LINE_LENGTH];
    char album[MAX_LINE_LENGTH];
    char title[MAX_LINE_LENGTH];

    // Check if correct number of arguments
    if (argc!= 3) {
        printf("Usage: %s <filename> <output_filename>\n", argv[0]);
        exit(1);
    }

    // Extract metadata
    extract_metadata(argv[1], artist, album, title);

    // Write metadata to output file
    FILE* output_file;
    output_file = fopen(argv[2], "w");
    if (output_file == NULL) {
        printf("Error: could not create output file %s\n", argv[2]);
        exit(1);
    }
    fprintf(output_file, "Artist: %s\n", artist);
    fprintf(output_file, "Album: %s\n", album);
    fprintf(output_file, "Title: %s\n", title);
    fclose(output_file);

    return 0;
}