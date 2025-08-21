//Falcon-180B DATASET v1.0 Category: Metadata Extractor ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024

// Function prototypes
int is_metadata_line(char *line);
void extract_metadata(FILE *file, char *filename);

int main(int argc, char *argv[]) {
    if (argc!= 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    char *filename = argv[1];
    FILE *file = fopen(filename, "r");

    if (file == NULL) {
        printf("Error opening file %s\n", filename);
        return 1;
    }

    char line[MAX_LINE_LENGTH];
    while (fgets(line, MAX_LINE_LENGTH, file)!= NULL) {
        if (is_metadata_line(line)) {
            extract_metadata(file, filename);
        }
    }

    fclose(file);
    return 0;
}

int is_metadata_line(char *line) {
    int i;
    for (i = 0; i < strlen(line); i++) {
        if (line[i] == '#') {
            return 1;
        }
    }
    return 0;
}

void extract_metadata(FILE *file, char *filename) {
    char line[MAX_LINE_LENGTH];
    int in_metadata = 0;
    while (fgets(line, MAX_LINE_LENGTH, file)!= NULL) {
        if (is_metadata_line(line)) {
            if (!in_metadata) {
                printf("Found metadata in file %s:\n", filename);
            }
            in_metadata = 1;
        } else if (in_metadata) {
            printf("%s", line);
        }
    }
}