//GPT-4o-mini DATASET v1.0 Category: Metadata Extractor ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 256
#define MAX_TITLE_LENGTH 50
#define MAX_AUTHOR_LENGTH 50
#define MAX_DATE_LENGTH 20

typedef struct {
    char title[MAX_TITLE_LENGTH];
    char author[MAX_AUTHOR_LENGTH];
    char creation_date[MAX_DATE_LENGTH];
} Metadata;

void extract_metadata(const char *filename, Metadata *metadata) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Failed to open file");
        return;
    }

    char line[MAX_LINE_LENGTH];
    while (fgets(line, sizeof(line), file)) {
        if (strstr(line, "Title:")) {
            sscanf(line, "Title: %[^\n]", metadata->title);
        } else if (strstr(line, "Author:")) {
            sscanf(line, "Author: %[^\n]", metadata->author);
        } else if (strstr(line, "Creation Date:")) {
            sscanf(line, "Creation Date: %[^\n]", metadata->creation_date);
        }
    }

    fclose(file);
}

void print_metadata(const Metadata *metadata) {
    printf("Extracted Metadata:\n");
    printf("Title: %s\n", metadata->title);
    printf("Author: %s\n", metadata->author);
    printf("Creation Date: %s\n", metadata->creation_date);
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <metadata_file>\n", argv[0]);
        return EXIT_FAILURE;
    }

    Metadata metadata = {"", "", ""};
    extract_metadata(argv[1], &metadata);
    print_metadata(&metadata);

    return EXIT_SUCCESS;
}