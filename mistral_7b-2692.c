//MISTRAL-7B DATASET v1.0 Category: Metadata Extractor ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// Metadata structure
typedef struct {
    char name[50];
    int age;
    float height;
} Person;

// Function to extract metadata from a binary file
void extract_metadata(FILE *file, Person *person) {
    fseek(file, -sizeof(Person), SEEK_END); // Seek to the end of the file
    fread(person, sizeof(Person), 1, file); // Read the metadata into the person struct
}

int main(int argc, char *argv[]) {
    // Check for valid command line arguments
    if (argc != 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    // Open the file for binary reading
    FILE *file = fopen(argv[1], "rb");
    if (!file) {
        perror("Error opening file");
        return 1;
    }

    // Allocate memory for the metadata
    Person metadata;

    // Extract metadata from the file
    extract_metadata(file, &metadata);

    // Print the extracted metadata in an energetic style
    printf("=============== MEET THE METADATA ===============\n");
    printf("Name: %s\n", metadata.name);
    printf("Age: %d\n", metadata.age);
    printf("Height: %.2f meters\n", metadata.height);
    printf("=============== ENERGY LEVELS ===============\n");
    printf("Name: %s\n", metadata.name);
    printf("Age: %d is AWESOME!\n", metadata.age);
    printf("Height: %.2f meters = %d inches\n", metadata.height, (int)(metadata.height * 39.37));
    printf("=============== AMAZING FACTS ===============\n");
    if (metadata.age < 18) {
        printf("%s is still growing!\n", metadata.name);
    } else {
        printf("%s is a fully grown %s!\n", metadata.name, metadata.height > 1.8 ? "GIANT" : "PERSON");
    }

    // Close the file and free the memory
    fclose(file);

    return 0;
}