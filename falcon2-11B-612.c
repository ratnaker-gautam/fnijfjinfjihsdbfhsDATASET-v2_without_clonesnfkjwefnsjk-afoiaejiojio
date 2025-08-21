//Falcon2-11B DATASET v1.0 Category: Metadata Extractor ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define a structure to hold metadata information
typedef struct {
    char* name;
    int age;
    float salary;
} Person;

// Function to extract metadata from a file
void extractMetadata(FILE* file) {
    fseek(file, 0, SEEK_END);
    int fileSize = ftell(file);
    fseek(file, 0, SEEK_SET);

    // Allocate memory for the metadata
    Person* metadata = (Person*)malloc(sizeof(Person) * fileSize);
    if (!metadata) {
        printf("Failed to allocate memory for metadata\n");
        return;
    }

    // Read metadata from the file
    int bytesRead = fread(metadata, sizeof(Person), fileSize, file);
    if (bytesRead!= fileSize) {
        printf("Failed to read metadata from the file\n");
        free(metadata);
        return;
    }

    // Print the extracted metadata
    for (int i = 0; i < fileSize; i++) {
        printf("Name: %s, Age: %d, Salary: %f\n", metadata[i].name, metadata[i].age, metadata[i].salary);
    }

    // Free the memory allocated for metadata
    free(metadata);
}

int main() {
    FILE* file = fopen("metadata.txt", "rb");
    if (!file) {
        printf("Failed to open file\n");
        return 1;
    }

    // Call the metadata extraction function
    extractMetadata(file);

    // Close the file
    fclose(file);

    return 0;
}