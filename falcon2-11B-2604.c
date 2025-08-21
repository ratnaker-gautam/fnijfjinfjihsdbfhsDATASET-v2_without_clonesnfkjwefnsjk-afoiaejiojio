//Falcon2-11B DATASET v1.0 Category: File Backup System ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to create a backup of a file
void backupFile(const char* fileName, const char* backupName) {
    FILE* fp = fopen(fileName, "r");
    if (fp == NULL) {
        fprintf(stderr, "Error: Could not open file %s for reading.\n", fileName);
        return;
    }
    
    FILE* fpBackup = fopen(backupName, "w");
    if (fpBackup == NULL) {
        fprintf(stderr, "Error: Could not open backup file %s for writing.\n", backupName);
        fclose(fp);
        return;
    }
    
    // Read file contents and write them to the backup file
    char buffer[1024];
    while (fgets(buffer, sizeof(buffer), fp)!= NULL) {
        fprintf(fpBackup, "%s", buffer);
    }
    
    fclose(fp);
    fclose(fpBackup);
}

// Function to restore a file from its backup
void restoreFile(const char* fileName, const char* backupName) {
    FILE* fp = fopen(fileName, "w");
    if (fp == NULL) {
        fprintf(stderr, "Error: Could not open file %s for writing.\n", fileName);
        return;
    }
    
    FILE* fpBackup = fopen(backupName, "r");
    if (fpBackup == NULL) {
        fprintf(stderr, "Error: Could not open backup file %s for reading.\n", backupName);
        fclose(fp);
        return;
    }
    
    // Read backup file contents and write them to the file
    char buffer[1024];
    while (fgets(buffer, sizeof(buffer), fpBackup)!= NULL) {
        fprintf(fp, "%s", buffer);
    }
    
    fclose(fp);
    fclose(fpBackup);
}

int main() {
    // Create a backup of the file "original.txt"
    const char* fileName = "original.txt";
    const char* backupName = "backup.txt";
    backupFile(fileName, backupName);
    
    // Restore the file from its backup
    restoreFile(fileName, backupName);
    
    return 0;
}