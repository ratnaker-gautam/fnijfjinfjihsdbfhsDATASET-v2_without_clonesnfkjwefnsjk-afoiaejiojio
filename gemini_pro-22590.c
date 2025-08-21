//GEMINI-pro DATASET v1.0 Category: Word Count Tool ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main(int argc, char *argv[]) {
    // Check if the user provided a file name
    if (argc < 2) {
        printf("Usage: %s <file name>\n", argv[0]);
        return 1;
    }

    // Open the file
    FILE *file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error opening file %s\n", argv[1]);
        return 1;
    }

    // Allocate memory for the file contents
    char *contents = malloc(1024);
    if (contents == NULL) {
        printf("Error allocating memory\n");
        fclose(file);
        return 1;
    }

    // Read the file contents into memory
    size_t size = fread(contents, 1, 1024, file);
    if (size == 0) {
        printf("Error reading file %s\n", argv[1]);
        fclose(file);
        free(contents);
        return 1;
    }

    // Close the file
    fclose(file);

    // Count the number of words in the file contents
    int words = 0;
    char *word = strtok(contents, " ");
    while (word != NULL) {
        words++;
        word = strtok(NULL, " ");
    }

    // Print the number of words to the console
    printf("The file %s contains %d words.\n", argv[1], words);

    // Free the memory allocated for the file contents
    free(contents);

    return 0;
}