//MISTRAL-7B DATASET v1.0 Category: File handling ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to read a file and store its content in a character array
void readFile(const char *fileName, char *buffer, int *size) {
    FILE *file;
    char c;
    int counter = 0;

    file = fopen(fileName, "r");
    if (file == NULL) {
        perror("Error opening file");
        exit(EXIT_FAILURE);
    }

    while ((c = fgetc(file)) != EOF) {
        buffer[counter++] = c;
    }

    fclose(file);
    *size = counter;
}

// Function to write a character array to a file
void writeFile(const char *fileName, const char *buffer, int size) {
    FILE *file;

    file = fopen(fileName, "w");
    if (file == NULL) {
        perror("Error opening file for writing");
        exit(EXIT_FAILURE);
    }

    for (int i = size - 1; i >= 0; --i) {
        fputc(buffer[i], file);
    }

    fclose(file);
}

int main(int argc, char *argv[]) {
    if (argc != 3) {
        printf("Usage: %s <input_file> <output_file>\n", argv[0]);
        return EXIT_FAILURE;
    }

    const char *inputFileName = argv[1];
    const char *outputFileName = argv[2];

    char buffer[1024];
    int size;

    // Read the input file
    readFile(inputFileName, buffer, &size);

    // Write the content of the input file to the output file in reverse order
    writeFile(outputFileName, buffer, size);

    printf("Thank you for using this program! The content of '%s' has been reversed and written to '%s'.\n", inputFileName, outputFileName);

    return EXIT_SUCCESS;
}