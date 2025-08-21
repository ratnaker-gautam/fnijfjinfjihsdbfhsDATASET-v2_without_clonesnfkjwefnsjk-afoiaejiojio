//Falcon2-11B DATASET v1.0 Category: File Encyptor ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void encryptFile(char* inputFilename, char* outputFilename) {
    // Open the input file for reading
    FILE* inputFile = fopen(inputFilename, "r");
    if (inputFile == NULL) {
        printf("Error: Unable to open the input file.\n");
        return;
    }

    // Open the output file for writing
    FILE* outputFile = fopen(outputFilename, "w");
    if (outputFile == NULL) {
        fclose(inputFile);
        printf("Error: Unable to open the output file.\n");
        return;
    }

    // Read the input file line by line
    char line[256];
    while (fgets(line, sizeof(line), inputFile)) {
        // Encrypt the line
        char encryptedLine[256];
        int i;
        for (i = 0; i < strlen(line); i++) {
            encryptedLine[i] = line[i] ^ 0x55;
        }

        // Write the encrypted line to the output file
        fputs(encryptedLine, outputFile);
        fputs("\n", outputFile);
    }

    // Close the input and output files
    fclose(inputFile);
    fclose(outputFile);
}

int main() {
    // Get the input and output filenames from the user
    printf("Enter the input filename: ");
    char inputFilename[256];
    fgets(inputFilename, sizeof(inputFilename), stdin);
    inputFilename[strcspn(inputFilename, "\n")] = '\0';

    printf("Enter the output filename: ");
    char outputFilename[256];
    fgets(outputFilename, sizeof(outputFilename), stdin);
    outputFilename[strcspn(outputFilename, "\n")] = '\0';

    // Call the encryption function
    encryptFile(inputFilename, outputFilename);

    return 0;
}