//Falcon2-11B DATASET v1.0 Category: File Backup System ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to backup a file
void backupFile(char *fileName) {
    FILE *file, *backup;
    char backupFileName[100];

    // Open the file for reading
    file = fopen(fileName, "r");
    if (file == NULL) {
        printf("Error opening file\n");
        return;
    }

    // Create a backup file name
    sprintf(backupFileName, "%s.bak", fileName);

    // Open the backup file for writing
    backup = fopen(backupFileName, "w");
    if (backup == NULL) {
        printf("Error creating backup file\n");
        fclose(file);
        return;
    }

    // Copy the contents of the original file to the backup file
    fseek(file, 0, SEEK_END);
    long size = ftell(file);
    rewind(file);

    fseek(backup, 0, SEEK_END);
    fwrite(file, 1, size, backup);
    fclose(file);
    fclose(backup);

    printf("Backup of %s created successfully\n", fileName);
}

// Main function
int main() {
    char fileName[100];

    // Prompt user for file name
    printf("Enter file name: ");
    fgets(fileName, sizeof(fileName), stdin);

    // Remove any newline characters from the input
    fileName[strcspn(fileName, "\n")] = '\0';

    // Backup the file
    backupFile(fileName);

    return 0;
}