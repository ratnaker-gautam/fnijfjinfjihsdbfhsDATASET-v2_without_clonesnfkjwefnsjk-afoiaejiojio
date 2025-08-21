//Falcon-180B DATASET v1.0 Category: Metadata Extractor ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of metadata fields
#define MAX_METADATA_FIELDS 100

// Define the structure for each metadata field
typedef struct {
    char *key;
    char *value;
} MetadataField;

// Define the structure for all metadata fields
typedef struct {
    int num_fields;
    MetadataField fields[MAX_METADATA_FIELDS];
} Metadata;

// Function to initialize the metadata structure
void init_metadata(Metadata *metadata) {
    metadata->num_fields = 0;
}

// Function to add a metadata field
void add_metadata_field(Metadata *metadata, char *key, char *value) {
    if (metadata->num_fields >= MAX_METADATA_FIELDS) {
        printf("Error: Reached maximum number of metadata fields.\n");
        return;
    }
    metadata->fields[metadata->num_fields].key = strdup(key);
    metadata->fields[metadata->num_fields].value = strdup(value);
    metadata->num_fields++;
}

// Function to print the metadata fields
void print_metadata(Metadata *metadata) {
    printf("Metadata:\n");
    for (int i = 0; i < metadata->num_fields; i++) {
        printf("%s: %s\n", metadata->fields[i].key, metadata->fields[i].value);
    }
}

// Function to extract metadata from a file
void extract_metadata(FILE *file, Metadata *metadata) {
    char line[1024];
    while (fgets(line, sizeof(line), file)!= NULL) {
        char *key = strtok(line, " \t\n\r\f\v:");
        char *value = strtok(NULL, " \t\n\r\f\v");
        if (key!= NULL && value!= NULL) {
            add_metadata_field(metadata, key, value);
        }
    }
}

int main() {
    // Initialize the metadata structure
    Metadata metadata;
    init_metadata(&metadata);

    // Extract metadata from a file
    FILE *file = fopen("example.txt", "r");
    if (file == NULL) {
        printf("Error: Could not open file.\n");
        return 1;
    }
    extract_metadata(file, &metadata);
    fclose(file);

    // Print the metadata fields
    print_metadata(&metadata);

    return 0;
}