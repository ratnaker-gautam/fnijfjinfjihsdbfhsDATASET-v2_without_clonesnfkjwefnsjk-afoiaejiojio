//GPT-4o-mini DATASET v1.0 Category: Data recovery tool ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BUFFER_SIZE 1024
#define MAX_FILES 100

typedef struct {
    char name[256];
    long size;
    int retrieved;
} FileInfo;

void displayMenu();
void createDummyFiles(const char* directory);
void recoverFiles(const char* directory);
void getFileNames(const char* directory, FileInfo* files, int* count);
void recoverFile(const char* filePath, const char* recoveryPath);
void writeFileMetadata(const char* filePath, long size, const char* recoveryPath);

int main() {
    const char* directory = "./dummy_files"; // Change this path as needed
    createDummyFiles(directory);
    
    printf("File Recovery Tool\n");
    while (1) {
        displayMenu();
        int choice;
        scanf("%d", &choice);
        
        switch (choice) {
            case 1:
                recoverFiles(directory);
                break;
            case 2:
                printf("Exiting the program.\n");
                exit(0);
                break;
            default:
                printf("Invalid choice. Please try again.\n");
                break;
        }
    }
    
    return 0;
}

void displayMenu() {
    printf("\n--- Main Menu ---\n");
    printf("1. Recover Files\n");
    printf("2. Exit\n");
    printf("Enter your choice: ");
}

void createDummyFiles(const char* directory) {
    char filePath[300];
    FILE *file;

    for (int i = 1; i <= 5; i++) {
        snprintf(filePath, sizeof(filePath), "%s/dummy_file_%d.txt", directory, i);
        file = fopen(filePath, "w");
        if (file) {
            for (int j = 0; j < 10; j++) {
                fprintf(file, "This is line %d in file %d.\n", j + 1, i);
            }
            fclose(file);
        } else {
            perror("Failed to create dummy file");
        }
    }
}

void recoverFiles(const char* directory) {
    FileInfo files[MAX_FILES];
    int fileCount = 0;
    
    getFileNames(directory, files, &fileCount);
    
    if (fileCount == 0) {
        printf("No files found to recover.\n");
        return;
    }
    
    char recoveryPath[300];
    printf("Enter recovery path (e.g. './recovered_files/'): ");
    scanf("%s", recoveryPath);
    
    for (int i = 0; i < fileCount; i++) {
        if (!files[i].retrieved) {
            recoverFile(files[i].name, recoveryPath);
            files[i].retrieved = 1; // Mark as retrieved
        }
    }

    printf("Recovery process completed!\n");
}

void getFileNames(const char* directory, FileInfo* files, int* count) {
    FILE *fp;
    char command[300];
    
    snprintf(command, sizeof(command), "ls %s > temp_file.txt", directory);
    system(command);

    fp = fopen("temp_file.txt", "r");
    if (fp == NULL) {
        perror("Failed to open temp file");
        return;
    }
    
    char fileName[256];
    while (fgets(fileName, sizeof(fileName), fp) != NULL) {
        fileName[strcspn(fileName, "\n")] = 0; // Remove newline
        snprintf(files[*count].name, sizeof(files[*count].name), "%s/%s", directory, fileName);
        
        // Assuming the size is 100 bytes for dummy files for simplicity
        files[*count].size = 100; // Placeholder size
        files[*count].retrieved = 0;
        (*count)++;
    }
    fclose(fp);
    system("rm temp_file.txt"); // Clean up
}

void recoverFile(const char* filePath, const char* recoveryPath) {
    char buffer[BUFFER_SIZE];
    FILE *srcFile = fopen(filePath, "r");
    
    if (srcFile == NULL) {
        perror("Error opening source file for recovery");
        return;
    }
    
    char recoveryFilePath[300];
    snprintf(recoveryFilePath, sizeof(recoveryFilePath), "%s/%s", recoveryPath, strrchr(filePath, '/') + 1);
    FILE *destFile = fopen(recoveryFilePath, "w");
    
    if (destFile == NULL) {
        perror("Error opening destination file for recovery");
        fclose(srcFile);
        return;
    }
    
    while (fgets(buffer, sizeof(buffer), srcFile) != NULL) {
        fputs(buffer, destFile);
    }
    
    fclose(srcFile);
    fclose(destFile);
    writeFileMetadata(recoveryFilePath, 100, recoveryPath); // Assuming size is 100 bytes
    printf("Recovered: %s\n", recoveryFilePath);
}

void writeFileMetadata(const char* filePath, long size, const char* recoveryPath) {
    char metadataPath[300];
    snprintf(metadataPath, sizeof(metadataPath), "%s/recovery_metadata.txt", recoveryPath);
    
    FILE *metaFile = fopen(metadataPath, "a");
    if (metaFile) {
        fprintf(metaFile, "Recovered File: %s, Size: %ld bytes\n", filePath, size);
        fclose(metaFile);
    } else {
        perror("Failed to write metadata");
    }
}