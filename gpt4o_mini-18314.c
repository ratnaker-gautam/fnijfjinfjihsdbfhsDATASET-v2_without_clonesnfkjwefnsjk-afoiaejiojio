//GPT-4o-mini DATASET v1.0 Category: File Backup System ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void displayWelcomeMessage() {
    printf("Welcome to the File Backup System!\n");
    printf("You can create backups of your important files easily.\n");
    printf("Let's get started...\n\n");
}

void displayInstructions() {
    printf("Instructions:\n");
    printf("1. Enter the name of the file you wish to back up.\n");
    printf("2. Enter the name of the backup file.\n");
    printf("3. The system will create a copy of your file in the specified location.\n");
    printf("If you want to exit, type 'exit' when prompted for a filename.\n\n");
}

FILE* openFile(const char* filename, const char* mode) {
    FILE* file = fopen(filename, mode);
    if (file == NULL) {
        perror("Error opening file");
        return NULL;
    }
    return file;
}

void backupFile(const char* source, const char* destination) {
    FILE *srcFile = openFile(source, "rb");
    if (srcFile == NULL) {
        return; // Error message already displayed in openFile
    }

    FILE *destFile = openFile(destination, "wb");
    if (destFile == NULL) {
        fclose(srcFile); // Close the source file before exiting
        return; // Error message already displayed in openFile
    }

    char buffer[1024]; // Buffer to hold file data temporarily
    size_t bytesRead;

    while ((bytesRead = fread(buffer, sizeof(char), sizeof(buffer), srcFile)) > 0) {
        fwrite(buffer, sizeof(char), bytesRead, destFile);
    }

    printf("Backup successful! File copied from '%s' to '%s'\n", source, destination);

    fclose(srcFile);
    fclose(destFile);
}

int main() {
    displayWelcomeMessage();
    displayInstructions();

    char sourceFilename[256];
    char destinationFilename[256];

    while (1) {
        printf("Enter the file to back up (or type 'exit' to quit): ");
        fgets(sourceFilename, sizeof(sourceFilename), stdin);
        sourceFilename[strcspn(sourceFilename, "\n")] = 0; // Remove newline character

        if (strcmp(sourceFilename, "exit") == 0) {
            printf("Exiting the program. Goodbye!\n");
            break;
        }

        printf("Enter the destination file name for backup: ");
        fgets(destinationFilename, sizeof(destinationFilename), stdin);
        destinationFilename[strcspn(destinationFilename, "\n")] = 0; // Remove newline character

        backupFile(sourceFilename, destinationFilename);
    }

    return 0;
}