//GPT-4o-mini DATASET v1.0 Category: Metadata Extractor ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_METADATA_SIZE 1024
#define MAX_LINE_SIZE 256

typedef struct {
    char *title;
    char *author;
    char *date;
    char *keywords;
} Metadata;

void initialize_metadata(Metadata *metadata) {
    metadata->title = NULL;
    metadata->author = NULL;
    metadata->date = NULL;
    metadata->keywords = NULL;
}

void free_metadata(Metadata *metadata) {
    free(metadata->title);
    free(metadata->author);
    free(metadata->date);
    free(metadata->keywords);
}

void extract_metadata(const char *filename, Metadata *metadata) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        fprintf(stderr, "Error opening file: %s\n", filename);
        return;
    }

    char line[MAX_LINE_SIZE];
    while (fgets(line, sizeof(line), file)) {
        if (strstr(line, "Title:")) {
            metadata->title = strdup(line + 6);
        } else if (strstr(line, "Author:")) {
            metadata->author = strdup(line + 7);
        } else if (strstr(line, "Date:")) {
            metadata->date = strdup(line + 6);
        } else if (strstr(line, "Keywords:")) {
            metadata->keywords = strdup(line + 10);
        }
    }

    fclose(file);
}

void print_metadata(const Metadata *metadata) {
    printf("Metadata Information:\n");
    if (metadata->title) {
        printf("Title: %s", metadata->title);
    } else {
        printf("Title: Not found\n");
    }
    if (metadata->author) {
        printf("Author: %s", metadata->author);
    } else {
        printf("Author: Not found\n");
    }
    if (metadata->date) {
        printf("Date: %s", metadata->date);
    } else {
        printf("Date: Not found\n");
    }
    if (metadata->keywords) {
        printf("Keywords: %s", metadata->keywords);
    } else {
        printf("Keywords: Not found\n");
    }
}

void write_metadata_to_file(const Metadata *metadata, const char *output_filename) {
    FILE *output_file = fopen(output_filename, "w");
    if (!output_file) {
        fprintf(stderr, "Error opening output file: %s\n", output_filename);
        return;
    }

    fprintf(output_file, "Title: %s", metadata->title ? metadata->title : "Not found");
    fprintf(output_file, "Author: %s", metadata->author ? metadata->author : "Not found");
    fprintf(output_file, "Date: %s", metadata->date ? metadata->date : "Not found");
    fprintf(output_file, "Keywords: %s", metadata->keywords ? metadata->keywords : "Not found");

    fclose(output_file);
}

int main(int argc, char *argv[]) {
    if (argc != 3) {
        fprintf(stderr, "Usage: %s <input_file> <output_file>\n", argv[0]);
        return EXIT_FAILURE;
    }

    Metadata metadata;
    initialize_metadata(&metadata);

    extract_metadata(argv[1], &metadata);
    print_metadata(&metadata);
    write_metadata_to_file(&metadata, argv[2]);

    free_metadata(&metadata);
    return EXIT_SUCCESS;
}