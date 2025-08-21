//GEMINI-pro DATASET v1.0 Category: Metadata Extractor ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TAG_NAME_LEN 32
#define MAX_TAG_VALUE_LEN 256
#define MAX_TAGS 100

typedef struct {
    char name[MAX_TAG_NAME_LEN];
    char value[MAX_TAG_VALUE_LEN];
} Tag;

typedef struct {
    Tag tags[MAX_TAGS];
    int num_tags;
} Metadata;

// Reads the metadata from a file and stores it in a Metadata structure.
// Returns 0 on success, -1 on error.
int read_metadata(const char *filename, Metadata *metadata) {
    FILE *fp = fopen(filename, "r");
    if (fp == NULL) {
        return -1;
    }

    // Initialize the metadata structure.
    metadata->num_tags = 0;

    // Read the tags from the file.
    while (1) {
        // Read the tag name.
        char tag_name[MAX_TAG_NAME_LEN];
        if (fscanf(fp, "%s", tag_name) != 1) {
            break;
        }

        // Read the tag value.
        char tag_value[MAX_TAG_VALUE_LEN];
        if (fscanf(fp, "%s", tag_value) != 1) {
            return -1;
        }

        // Store the tag in the metadata structure.
        strcpy(metadata->tags[metadata->num_tags].name, tag_name);
        strcpy(metadata->tags[metadata->num_tags].value, tag_value);
        metadata->num_tags++;
    }

    // Close the file.
    fclose(fp);

    return 0;
}

// Prints the metadata to the console.
void print_metadata(const Metadata *metadata) {
    for (int i = 0; i < metadata->num_tags; i++) {
        printf("%s: %s\n", metadata->tags[i].name, metadata->tags[i].value);
    }
}

// Extracts the metadata from a file and prints it to the console.
int main(int argc, char **argv) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return EXIT_FAILURE;
    }

    // Read the metadata from the file.
    Metadata metadata;
    int rc = read_metadata(argv[1], &metadata);
    if (rc != 0) {
        fprintf(stderr, "Error reading metadata from file: %s\n", argv[1]);
        return EXIT_FAILURE;
    }

    // Print the metadata to the console.
    print_metadata(&metadata);

    return EXIT_SUCCESS;
}