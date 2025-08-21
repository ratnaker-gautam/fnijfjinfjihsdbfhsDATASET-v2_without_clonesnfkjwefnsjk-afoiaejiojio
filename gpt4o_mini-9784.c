//GPT-4o-mini DATASET v1.0 Category: File Synchronizer ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/stat.h>

#define BUFFER_SIZE 1024

void synchronize_files(const char *source, const char *destination) {
    FILE *srcFile, *destFile;
    char buffer[BUFFER_SIZE];
    size_t bytesRead, bytesWritten;

    // Open the source file for reading
    srcFile = fopen(source, "rb");
    if (srcFile == NULL) {
        perror("Failed to open source file");
        exit(EXIT_FAILURE);
    }
    
    // Open the destination file for writing
    destFile = fopen(destination, "wb");
    if (destFile == NULL) {
        perror("Failed to open destination file");
        fclose(srcFile);
        exit(EXIT_FAILURE);
    }

    // Copy contents from source to destination
    while ((bytesRead = fread(buffer, 1, BUFFER_SIZE, srcFile)) > 0) {
        bytesWritten = fwrite(buffer, 1, bytesRead, destFile);
        if (bytesWritten < bytesRead) {
            perror("Error writing to destination file");
            fclose(srcFile);
            fclose(destFile);
            exit(EXIT_FAILURE);
        }
    }

    // Clean up
    fclose(srcFile);
    fclose(destFile);

    printf("Successfully synchronized %s to %s!\n", source, destination);
}

int file_exists(const char *filename) {
    struct stat buffer;
    return (stat(filename, &buffer) == 0);
}

int main(int argc, char *argv[]) {
    if (argc != 3) {
        fprintf(stderr, "Usage: %s <source_file> <destination_file>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    const char *sourceFile = argv[1];
    const char *destinationFile = argv[2];

    printf("Welcome to the File Synchronizer!\n");
    printf("Let's synchronize %s with %s...\n", sourceFile, destinationFile);

    // Check if source file exists
    if (!file_exists(sourceFile)) {
        fprintf(stderr, "Error: Source file '%s' does not exist!\n", sourceFile);
        exit(EXIT_FAILURE);
    }
    
    // Synchronize the files
    synchronize_files(sourceFile, destinationFile);

    printf("All done! The files are now in sync. Happy coding!\n");

    return 0;
}