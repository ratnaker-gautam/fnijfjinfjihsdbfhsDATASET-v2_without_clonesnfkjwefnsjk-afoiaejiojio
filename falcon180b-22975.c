//Falcon-180B DATASET v1.0 Category: Metadata Extractor ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum length of a metadata field
#define MAX_FIELD_LENGTH 256

// Define the maximum number of metadata fields
#define MAX_FIELDS 100

// Define the structure of the metadata field
typedef struct {
    char key[MAX_FIELD_LENGTH];
    char value[MAX_FIELD_LENGTH];
} MetadataField;

// Define the structure of the metadata
typedef struct {
    MetadataField fields[MAX_FIELDS];
    int num_fields;
} Metadata;

// Function to initialize the metadata structure
void metadata_init(Metadata* metadata) {
    metadata->num_fields = 0;
}

// Function to add a new metadata field
void metadata_add_field(Metadata* metadata, const char* key, const char* value) {
    if (metadata->num_fields >= MAX_FIELDS) {
        printf("Error: Maximum number of metadata fields reached.\n");
        return;
    }

    strcpy(metadata->fields[metadata->num_fields].key, key);
    strcpy(metadata->fields[metadata->num_fields].value, value);
    metadata->num_fields++;
}

// Function to print the metadata
void metadata_print(const Metadata* metadata) {
    printf("Metadata:\n");
    for (int i = 0; i < metadata->num_fields; i++) {
        printf("%s: %s\n", metadata->fields[i].key, metadata->fields[i].value);
    }
}

// Function to extract metadata from a file
Metadata* metadata_extract_from_file(const char* filename) {
    // Open the file for reading
    FILE* file = fopen(filename, "r");
    if (file == NULL) {
        printf("Error: Could not open file.\n");
        return NULL;
    }

    // Initialize the metadata structure
    Metadata metadata;
    metadata_init(&metadata);

    // Read the file line by line
    char line[MAX_FIELD_LENGTH];
    while (fgets(line, MAX_FIELD_LENGTH, file)!= NULL) {
        // Parse the line for metadata
        char* key = strtok(line, ":");
        if (key == NULL) {
            continue;
        }

        char* value = strtok(NULL, ":");
        if (value == NULL) {
            continue;
        }

        // Add the metadata field
        metadata_add_field(&metadata, key, value);
    }

    // Close the file
    fclose(file);

    return &metadata;
}

// Main function
int main() {
    // Extract metadata from a file
    Metadata* metadata = metadata_extract_from_file("metadata.txt");
    if (metadata == NULL) {
        return 1;
    }

    // Print the metadata
    metadata_print(metadata);

    return 0;
}