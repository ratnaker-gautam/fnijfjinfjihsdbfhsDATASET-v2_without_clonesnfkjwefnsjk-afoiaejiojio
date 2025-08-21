//Falcon-180B DATASET v1.0 Category: Metadata Extractor ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to extract metadata from a file
void extract_metadata(char *filename) {
    FILE *fp;
    char line[512];
    char *metadata;

    // Open the file
    fp = fopen(filename, "r");
    if (fp == NULL) {
        printf("Error: Could not open file %s\n", filename);
        exit(1);
    }

    // Read the first line of the file
    fgets(line, sizeof(line), fp);

    // Extract metadata from the first line
    if (strstr(line, "Title:")!= NULL) {
        metadata = strtok(line, ":");
        metadata = strtok(NULL, ":");
        printf("Title: %s\n", metadata);
    } else if (strstr(line, "Artist:")!= NULL) {
        metadata = strtok(line, ":");
        metadata = strtok(NULL, ":");
        printf("Artist: %s\n", metadata);
    } else if (strstr(line, "Album:")!= NULL) {
        metadata = strtok(line, ":");
        metadata = strtok(NULL, ":");
        printf("Album: %s\n", metadata);
    } else if (strstr(line, "Genre:")!= NULL) {
        metadata = strtok(line, ":");
        metadata = strtok(NULL, ":");
        printf("Genre: %s\n", metadata);
    } else if (strstr(line, "Year:")!= NULL) {
        metadata = strtok(line, ":");
        metadata = strtok(NULL, ":");
        printf("Year: %s\n", metadata);
    } else {
        printf("No metadata found in file %s\n", filename);
    }

    // Close the file
    fclose(fp);
}

int main(int argc, char *argv[]) {
    if (argc!= 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        exit(1);
    }

    // Extract metadata from the file
    extract_metadata(argv[1]);

    return 0;
}