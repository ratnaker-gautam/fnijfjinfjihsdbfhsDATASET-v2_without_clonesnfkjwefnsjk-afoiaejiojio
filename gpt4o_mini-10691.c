//GPT-4o-mini DATASET v1.0 Category: File system simulation ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Maximum number of files in the filesystem and name length
#define MAX_FILES 100
#define FILENAME_LENGTH 50

// File structure to store file information
typedef struct {
    char name[FILENAME_LENGTH];
    int size; // Size in bytes
    time_t created; // Creation timestamp
    int is_directory; // Flag for directory or file
} File;

// Simulated filesystem structure
typedef struct {
    File files[MAX_FILES];
    int count; // Current number of files
} FileSystem;

// Function prototypes
void initializeFileSystem(FileSystem *fs);
void createFile(FileSystem *fs, const char *name, int size, int is_directory);
void listFiles(const FileSystem *fs);
void deleteFile(FileSystem *fs, const char *name);
void configureFileSystem(FileSystem *fs);
void saveToFileSystem(const FileSystem *fs, const char *filename);
void loadFromFileSystem(FileSystem *fs, const char *filename);

int main() {
    FileSystem fs;
    char command[100];
    
    initializeFileSystem(&fs);
    configureFileSystem(&fs);

    while (1) {
        printf("Enter command (list, create, delete, save, load, exit): ");
        scanf("%s", command);
        
        if (strcmp(command, "list") == 0) {
            listFiles(&fs);
        } else if (strcmp(command, "create") == 0) {
            char name[FILENAME_LENGTH];
            int size;
            int is_directory;

            printf("Enter file name: ");
            scanf("%s", name);
            printf("Enter file size (bytes): ");
            scanf("%d", &size);
            printf("Is it a directory? (1 for yes, 0 for no): ");
            scanf("%d", &is_directory);
            
            createFile(&fs, name, size, is_directory);
        } else if (strcmp(command, "delete") == 0) {
            char name[FILENAME_LENGTH];
            printf("Enter file name to delete: ");
            scanf("%s", name);
            deleteFile(&fs, name);
        } else if (strcmp(command, "save") == 0) {
            char filename[FILENAME_LENGTH];
            printf("Enter filename to save to: ");
            scanf("%s", filename);
            saveToFileSystem(&fs, filename);
        } else if (strcmp(command, "load") == 0) {
            char filename[FILENAME_LENGTH];
            printf("Enter filename to load from: ");
            scanf("%s", filename);
            loadFromFileSystem(&fs, filename);
        } else if (strcmp(command, "exit") == 0) {
            break;
        } else {
            printf("Unknown command. Please try again.\n");
        }
    }
    
    return 0;
}

// Initialize the filesystem
void initializeFileSystem(FileSystem *fs) {
    fs->count = 0;
}

// Create a new file or directory in the filesystem
void createFile(FileSystem *fs, const char *name, int size, int is_directory) {
    if (fs->count >= MAX_FILES) {
        printf("Error: Cannot create new file, filesystem is full.\n");
        return;
    }
    
    strcpy(fs->files[fs->count].name, name);
    fs->files[fs->count].size = size;
    fs->files[fs->count].created = time(NULL);
    fs->files[fs->count].is_directory = is_directory;
    fs->count++;
    
    printf("File/Directory '%s' created successfully.\n", name);
}

// List all files in the filesystem
void listFiles(const FileSystem *fs) {
    if (fs->count == 0) {
        printf("No files in the filesystem.\n");
        return;
    }
    
    printf("Files in the filesystem:\n");
    for (int i = 0; i < fs->count; i++) {
        printf("[%s] %s (Size: %d bytes)\n", fs->files[i].is_directory ? "DIR" : "FILE", fs->files[i].name, fs->files[i].size);
    }
}

// Delete a file from the filesystem
void deleteFile(FileSystem *fs, const char *name) {
    for (int i = 0; i < fs->count; i++) {
        if (strcmp(fs->files[i].name, name) == 0) {
            for (int j = i; j < fs->count - 1; j++) {
                fs->files[j] = fs->files[j + 1];
            }
            fs->count--;
            printf("File '%s' deleted successfully.\n", name);
            return;
        }
    }
    printf("File '%s' not found.\n", name);
}

// Configure the filesystem with initial values
void configureFileSystem(FileSystem *fs) {
    createFile(fs, "Documents", 0, 1);
    createFile(fs, "Photos", 0, 1);
    createFile(fs, "video.mp4", 2048000, 0);
    createFile(fs, "music.mp3", 512000, 0);
}

// Save the current filesystem to a file
void saveToFileSystem(const FileSystem *fs, const char *filename) {
    FILE *file = fopen(filename, "wb");
    if (!file) {
        printf("Error opening file for writing.\n");
        return;
    }
    fwrite(fs, sizeof(FileSystem), 1, file);
    fclose(file);
    printf("Filesystem saved to '%s'.\n", filename);
}

// Load the filesystem from a file
void loadFromFileSystem(FileSystem *fs, const char *filename) {
    FILE *file = fopen(filename, "rb");
    if (!file) {
        printf("Error opening file for reading.\n");
        return;
    }
    fread(fs, sizeof(FileSystem), 1, file);
    fclose(file);
    printf("Filesystem loaded from '%s'.\n", filename);
}