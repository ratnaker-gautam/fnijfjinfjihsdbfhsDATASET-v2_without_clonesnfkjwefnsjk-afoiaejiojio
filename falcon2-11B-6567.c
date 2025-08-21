//Falcon2-11B DATASET v1.0 Category: File Backup System ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
#include <dirent.h>

// Function to create a backup of a file
void backupFile(const char* filePath, const char* backupPath) {
    // Open the file to be backed up
    FILE* f = fopen(filePath, "r");
    if (f == NULL) {
        fprintf(stderr, "Error: Failed to open file '%s' for backup\n", filePath);
        return;
    }
    
    // Open the backup file
    FILE* b = fopen(backupPath, "w");
    if (b == NULL) {
        fprintf(stderr, "Error: Failed to create backup file '%s'\n", backupPath);
        fclose(f);
        return;
    }
    
    // Copy the contents of the file to the backup file
    char buffer[1024];
    while (fgets(buffer, sizeof(buffer), f)!= NULL) {
        fputs(buffer, b);
    }
    
    // Close the files
    fclose(f);
    fclose(b);
}

// Function to list all files in a directory
void listFiles(const char* directory) {
    DIR* dir = opendir(directory);
    if (dir == NULL) {
        fprintf(stderr, "Error: Failed to open directory '%s'\n", directory);
        return;
    }
    
    // List all files in the directory
    struct dirent* entry;
    while ((entry = readdir(dir))!= NULL) {
        printf("%s\n", entry->d_name);
    }
    
    // Close the directory
    closedir(dir);
}

// Main function
int main(int argc, char* argv[]) {
    // Check for correct usage
    if (argc!= 3) {
        fprintf(stderr, "Usage: %s <file path> <backup path>\n", argv[0]);
        return 1;
    }
    
    // Check for existence of files
    struct stat fileStat;
    if (stat(argv[1], &fileStat) == -1) {
        fprintf(stderr, "Error: File '%s' does not exist\n", argv[1]);
        return 1;
    }
    
    // Check for existence of backup directory
    if (stat(argv[2], &fileStat) == -1) {
        if (mkdir(argv[2], 0755) == -1) {
            fprintf(stderr, "Error: Failed to create backup directory '%s'\n", argv[2]);
            return 1;
        }
    }
    
    // Backup the file
    backupFile(argv[1], argv[2]);
    
    // List files in the directory
    listFiles(argv[2]);
    
    return 0;
}