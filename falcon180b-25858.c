//Falcon-180B DATASET v1.0 Category: Metadata Extractor ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024

// Function to extract metadata from a given file
void extract_metadata(FILE *file, char *filename) {
    char line[MAX_LINE_LENGTH];
    int line_number = 0;
    while (fgets(line, MAX_LINE_LENGTH, file)!= NULL) {
        line_number++;
        // Check for copyright information
        if (strstr(line, "Copyright")!= NULL) {
            printf("Line %d: Copyright information found\n", line_number);
        }
        // Check for author information
        else if (strstr(line, "Author")!= NULL) {
            printf("Line %d: Author information found\n", line_number);
        }
        // Check for creation date
        else if (strstr(line, "Created")!= NULL) {
            printf("Line %d: Creation date found\n", line_number);
        }
        // Check for modification date
        else if (strstr(line, "Modified")!= NULL) {
            printf("Line %d: Modification date found\n", line_number);
        }
    }
}

int main(int argc, char *argv[]) {
    if (argc < 3) {
        printf("Usage: %s <filename> <search_string>\n", argv[0]);
        return 1;
    }

    char *filename = argv[1];
    char *search_string = argv[2];

    // Open the file for reading
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        printf("Error: Could not open file %s\n", filename);
        return 1;
    }

    // Extract metadata from the file
    extract_metadata(file, filename);

    // Close the file
    fclose(file);

    return 0;
}