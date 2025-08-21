//GEMINI-pro DATASET v1.0 Category: File Backup System ; Style: Ada Lovelace
// Ada Lovelace C File Backup System

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Constants
#define MAX_FILES 100
#define MAX_FILE_NAME_LEN 100
#define MAX_BUFFER_SIZE 1024

// Types
typedef struct {
    char name[MAX_FILE_NAME_LEN];
    char content[MAX_BUFFER_SIZE];
    int size;
    time_t timestamp;
} File;

// Global Variables
File files[MAX_FILES];
int numFiles = 0;

// Functions
void writeFile(const char *fileName, const char *content, int size);
void readFile(const char *fileName, char *buffer, int size);
void backupFile(const char *fileName, time_t timestamp);
void listFiles();
void restoreFile(const char *fileName, time_t timestamp);

// Main Function
int main() {
    // Write a test file
    writeFile("test.txt", "This is a test file.", 20);

    // Backup the file
    backupFile("test.txt", time(NULL));

    // List the files
    listFiles();

    // Restore the file to a previous version
    restoreFile("test.txt", time(NULL) - 3600);

    // List the files again
    listFiles();

    return 0;
}

// Function to write a file to the backup system
void writeFile(const char *fileName, const char *content, int size) {
    // Find an empty slot in the files array
    int i;
    for (i = 0; i < MAX_FILES; i++) {
        if (files[i].size == 0) {
            break;
        }
    }

    // If there is no empty slot, return an error
    if (i == MAX_FILES) {
        printf("Error: No more files can be added to the backup system.\n");
        return;
    }

    // Copy the file name, content, and size to the files array
    strcpy(files[i].name, fileName);
    memcpy(files[i].content, content, size);
    files[i].size = size;
    files[i].timestamp = time(NULL);

    // Increment the number of files
    numFiles++;
}

// Function to read a file from the backup system
void readFile(const char *fileName, char *buffer, int size) {
    // Find the file in the files array
    int i;
    for (i = 0; i < MAX_FILES; i++) {
        if (strcmp(files[i].name, fileName) == 0) {
            break;
        }
    }

    // If the file is not found, return an error
    if (i == MAX_FILES) {
        printf("Error: File not found in the backup system.\n");
        return;
    }

    // Copy the file content to the buffer
    memcpy(buffer, files[i].content, files[i].size);
}

// Function to backup a file to the backup system
void backupFile(const char *fileName, time_t timestamp) {
    // Find the file in the files array
    int i;
    for (i = 0; i < MAX_FILES; i++) {
        if (strcmp(files[i].name, fileName) == 0) {
            break;
        }
    }

    // If the file is not found, return an error
    if (i == MAX_FILES) {
        printf("Error: File not found in the backup system.\n");
        return;
    }

    // Update the file timestamp
    files[i].timestamp = timestamp;
}

// Function to list the files in the backup system
void listFiles() {
    // Print the header
    printf("Files in the backup system:\n");

    // Print the files
    int i;
    for (i = 0; i < MAX_FILES; i++) {
        if (files[i].size > 0) {
            printf("%s (%d bytes, %s)\n", files[i].name, files[i].size, ctime(&files[i].timestamp));
        }
    }
}

// Function to restore a file from the backup system
void restoreFile(const char *fileName, time_t timestamp) {
    // Find the file in the files array
    int i;
    for (i = 0; i < MAX_FILES; i++) {
        if (strcmp(files[i].name, fileName) == 0) {
            break;
        }
    }

    // If the file is not found, return an error
    if (i == MAX_FILES) {
        printf("Error: File not found in the backup system.\n");
        return;
    }

    // Find the latest version of the file that is older than the specified timestamp
    int j;
    for (j = i; j >= 0; j--) {
        if (files[j].timestamp <= timestamp) {
            break;
        }
    }

    // If no such version is found, return an error
    if (j < 0) {
        printf("Error: No version of the file is older than the specified timestamp.\n");
        return;
    }

    // Restore the file from the latest version found
    writeFile(fileName, files[j].content, files[j].size);
}