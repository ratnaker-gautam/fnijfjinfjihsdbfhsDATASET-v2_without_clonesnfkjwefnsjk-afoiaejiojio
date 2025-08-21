//Code Llama-13B DATASET v1.0 Category: Metadata Extractor ; Style: happy
/// A happy C Metadata Extractor example program

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/// Structure to store metadata
typedef struct {
    char *name;
    int age;
} Metadata;

/// Function to extract metadata from a file
Metadata extract_metadata(const char *filepath) {
    /// Open the file
    FILE *file = fopen(filepath, "r");
    if (!file) {
        fprintf(stderr, "Error opening file: %s\n", filepath);
        exit(1);
    }

    /// Read the metadata from the file
    char line[256];
    Metadata metadata;
    metadata.name = NULL;
    metadata.age = 0;
    while (fgets(line, sizeof(line), file)) {
        char *name = strtok(line, " ");
        if (name && strcmp(name, "name") == 0) {
            char *value = strtok(NULL, "\n");
            if (value) {
                metadata.name = strdup(value);
            }
        } else if (name && strcmp(name, "age") == 0) {
            char *value = strtok(NULL, "\n");
            if (value) {
                metadata.age = atoi(value);
            }
        }
    }

    /// Close the file
    fclose(file);

    /// Return the metadata
    return metadata;
}

/// Function to print the metadata
void print_metadata(const Metadata *metadata) {
    printf("Name: %s\n", metadata->name);
    printf("Age: %d\n", metadata->age);
}

/// Main function
int main() {
    /// Extract the metadata from a file
    const char *filepath = "metadata.txt";
    Metadata metadata = extract_metadata(filepath);

    /// Print the metadata
    print_metadata(&metadata);

    return 0;
}