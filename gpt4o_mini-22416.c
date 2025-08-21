//GPT-4o-mini DATASET v1.0 Category: File system simulation ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILES 100
#define FILENAME_LENGTH 50
#define MAX_DATA_LENGTH 1024

typedef struct File {
    char name[FILENAME_LENGTH];
    char data[MAX_DATA_LENGTH];
    int isOpen;
} File;

typedef struct FileSystem {
    File* files[MAX_FILES];
    int fileCount;
} FileSystem;

FileSystem fs;

void initializeFileSystem() {
    fs.fileCount = 0;
    for (int i = 0; i < MAX_FILES; i++) {
        fs.files[i] = NULL;
    }
}

File* createFile(const char* name) {
    if (fs.fileCount >= MAX_FILES) {
        printf("Error: Maximum file limit reached\n");
        return NULL;
    }
    File* newFile = (File*)malloc(sizeof(File));
    strcpy(newFile->name, name);
    newFile->data[0] = '\0'; // Initialize the data to empty
    newFile->isOpen = 0;
    fs.files[fs.fileCount++] = newFile;
    return newFile;
}

File* findFile(const char* name) {
    for (int i = 0; i < fs.fileCount; i++) {
        if (fs.files[i] && strcmp(fs.files[i]->name, name) == 0) {
            return fs.files[i];
        }
    }
    return NULL;
}

void deleteFile(const char* name) {
    for (int i = 0; i < fs.fileCount; i++) {
        if (fs.files[i] && strcmp(fs.files[i]->name, name) == 0) {
            free(fs.files[i]);
            fs.files[i] = fs.files[--fs.fileCount];
            printf("File \"%s\" deleted successfully.\n", name);
            return;
        }
    }
    printf("Error: File \"%s\" not found.\n", name);
}

void openFile(const char* name) {
    File* file = findFile(name);
    if (file) {
        file->isOpen = 1;
        printf("File \"%s\" opened.\n", name);
    } else {
        printf("Error: File \"%s\" not found.\n", name);
    }
}

void closeFile(const char* name) {
    File* file = findFile(name);
    if (file && file->isOpen) {
        file->isOpen = 0;
        printf("File \"%s\" closed.\n", name);
    } else {
        printf("Error: File \"%s\" either not found or not open.\n", name);
    }
}

void writeToFile(const char* name, const char* data) {
    File* file = findFile(name);
    if (file && file->isOpen) {
        strncat(file->data, data, MAX_DATA_LENGTH - strlen(file->data) - 1);
        printf("Written to file \"%s\": %s\n", name, data);
    } else {
        printf("Error: File \"%s\" either not found or not open.\n", name);
    }
}

void readFromFile(const char* name) {
    File* file = findFile(name);
    if (file) {
        printf("Contents of file \"%s\": %s\n", name, file->data);
    } else {
        printf("Error: File \"%s\" not found.\n", name);
    }
}

void listFiles() {
    printf("Listing files in the system:\n");
    for (int i = 0; i < fs.fileCount; i++) {
        if (fs.files[i]) {
            printf(" - %s (Open: %s)\n", fs.files[i]->name, fs.files[i]->isOpen ? "Yes" : "No");
        }
    }
}

void clearFileSystem() {
    for (int i = 0; i < fs.fileCount; i++) {
        free(fs.files[i]);
    }
    fs.fileCount = 0;
}

int main() {
    initializeFileSystem();
    
    createFile("example.txt");
    createFile("test.txt");
    
    listFiles();
    
    openFile("example.txt");
    writeToFile("example.txt", "Hello, this is a test.");
    readFromFile("example.txt");
    
    closeFile("example.txt");
    openFile("test.txt");
    writeToFile("test.txt", "Another test data.");
    readFromFile("test.txt");
    
    deleteFile("example.txt");
    listFiles();
    
    clearFileSystem();
    return 0;
}