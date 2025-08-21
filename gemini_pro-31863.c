//GEMINI-pro DATASET v1.0 Category: Metadata Extractor ; Style: protected
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

#define MAX_TAGS 100
#define MAX_TAG_NAME_SIZE 32
#define MAX_TAG_VALUE_SIZE 512

// Define a data structure to hold name-value pairs
typedef struct {
    char name[MAX_TAG_NAME_SIZE];
    char value[MAX_TAG_VALUE_SIZE];
} Tag;

// Define a data structure to hold an array of tags
typedef struct {
    int count;
    Tag tags[MAX_TAGS];
} TagList;

// Create a new metadata extractor
TagList* create_metadata_extractor() {
    TagList* extractor = malloc(sizeof(TagList));
    if (extractor == NULL) {
        perror("malloc");
        exit(EXIT_FAILURE);
    }
    extractor->count = 0;
    return extractor;
}

// Destroy a metadata extractor
void destroy_metadata_extractor(TagList* extractor) {
    free(extractor);
}

// Add a tag to a metadata extractor
void add_tag(TagList* extractor, char* name, char* value) {
    if (extractor->count >= MAX_TAGS) {
        fprintf(stderr, "Error: Too many tags\n");
        exit(EXIT_FAILURE);
    }
    strcpy(extractor->tags[extractor->count].name, name);
    strcpy(extractor->tags[extractor->count].value, value);
    extractor->count++;
}

// Print the tags in a metadata extractor
void print_tags(TagList* extractor) {
    for (int i = 0; i < extractor->count; i++) {
        printf("%s: %s\n", extractor->tags[i].name, extractor->tags[i].value);
    }
}

// Example usage
int main() {
    // Create a new metadata extractor
    TagList* extractor = create_metadata_extractor();

    // Add some tags to the extractor
    add_tag(extractor, "title", "Hello World");
    add_tag(extractor, "author", "John Doe");
    add_tag(extractor, "date", "2023-01-01");

    // Print the tags in the extractor
    print_tags(extractor);

    // Destroy the metadata extractor
    destroy_metadata_extractor(extractor);

    return EXIT_SUCCESS;
}