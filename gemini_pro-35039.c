//GEMINI-pro DATASET v1.0 Category: Data recovery tool ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main() {

    // File to be recovered
    char *filename = "data.txt";

    // Open the file
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        perror("Error opening file");
        return EXIT_FAILURE;
    }

    // Determine the size of the file
    fseek(file, 0, SEEK_END);
    long size = ftell(file);
    fseek(file, 0, SEEK_SET);

    // Allocate memory for the file contents
    char *contents = malloc(size);
    if (contents == NULL) {
        perror("Error allocating memory");
        fclose(file);
        return EXIT_FAILURE;
    }

    // Read the file contents into memory
    fread(contents, size, 1, file);
    fclose(file);

    // Write the file contents to a new file
    FILE *newFile = fopen("recovered.txt", "w");
    if (newFile == NULL) {
        perror("Error opening new file");
        free(contents);
        return EXIT_FAILURE;
    }

    fwrite(contents, size, 1, newFile);
    fclose(newFile);

    // Free the memory allocated for the file contents
    free(contents);

    // Success
    printf("File recovered successfully\n");
    return EXIT_SUCCESS;
}