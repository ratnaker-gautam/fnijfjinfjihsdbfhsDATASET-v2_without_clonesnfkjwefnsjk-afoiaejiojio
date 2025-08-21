//Falcon2-11B DATASET v1.0 Category: File Backup System ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to create a backup of the input file
void createBackup(const char* filename, const char* destination) {
    // Open the input file
    FILE* inputFile = fopen(filename, "rb");
    if (!inputFile) {
        fprintf(stderr, "Error opening input file.\n");
        return;
    }
    
    // Open the output file
    char outputFilename[100];
    sprintf(outputFilename, "%s/%s", destination, filename);
    FILE* outputFile = fopen(outputFilename, "wb");
    if (!outputFile) {
        fprintf(stderr, "Error opening output file.\n");
        fclose(inputFile);
        return;
    }
    
    // Read the input file into the output file
    char buffer[1024];
    size_t bytesRead = fread(buffer, 1, sizeof(buffer), inputFile);
    while (bytesRead > 0) {
        bytesRead = fwrite(buffer, 1, sizeof(buffer), outputFile);
        if (bytesRead < sizeof(buffer)) {
            fprintf(stderr, "Error writing output file.\n");
            fclose(inputFile);
            fclose(outputFile);
            return;
        }
    }
    
    // Close the files
    fclose(inputFile);
    fclose(outputFile);
}

int main(int argc, char* argv[]) {
    // Check for correct usage
    if (argc!= 3) {
        fprintf(stderr, "Usage: %s <input file> <destination directory>\n", argv[0]);
        return 1;
    }
    
    // Create a backup of the input file
    createBackup(argv[1], argv[2]);
    
    printf("Backup created successfully.\n");
    
    return 0;
}