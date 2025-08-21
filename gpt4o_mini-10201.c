//GPT-4o-mini DATASET v1.0 Category: File system simulation ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILES 100
#define MAX_FILENAME_LENGTH 50
#define MAX_FILESYSTEM_SIZE 1024  // In KB

typedef struct {
    char name[MAX_FILENAME_LENGTH];
    int size;  // Size in KB
    int in_use; // 1 for used, 0 for available
} File;

typedef struct {
    File files[MAX_FILES];
    int total_size; // Total size in KB
    int used_size;  // Used size in KB
} FileSystem;

void initializeFileSystem(FileSystem *fs) {
    fs->total_size = MAX_FILES * MAX_FILES;
    fs->used_size = 0;
    for (int i = 0; i < MAX_FILES; i++) {
        fs->files[i].in_use = 0;
        fs->files[i].size = 0;
        strcpy(fs->files[i].name, "");
    }
}

void createFile(FileSystem *fs, const char *filename, int size) {
    if (fs->used_size + size > fs->total_size) {
        printf("Cannot create file '%s': Not enough space in filesystem\n", filename);
        return;
    }
    for (int i = 0; i < MAX_FILES; i++) {
        if (fs->files[i].in_use == 0) {
            strcpy(fs->files[i].name, filename);
            fs->files[i].size = size;
            fs->files[i].in_use = 1;
            fs->used_size += size;
            printf("File '%s' created with size %d KB\n", filename, size);
            return;
        }
    }
    printf("Cannot create file: Maximum file limit reached!\n");
}

void deleteFile(FileSystem *fs, const char *filename) {
    for (int i = 0; i < MAX_FILES; i++) {
        if (fs->files[i].in_use && strcmp(fs->files[i].name, filename) == 0) {
            fs->used_size -= fs->files[i].size;
            fs->files[i].in_use = 0;
            fs->files[i].size = 0;
            strcpy(fs->files[i].name, "");
            printf("File '%s' deleted successfully\n", filename);
            return;
        }
    }
    printf("File '%s' not found\n", filename);
}

void listFiles(const FileSystem *fs) {
    printf("Listing files in filesystem:\n");
    for (int i = 0; i < MAX_FILES; i++) {
        if (fs->files[i].in_use) {
            printf(" - %s (%d KB)\n", fs->files[i].name, fs->files[i].size);
        }
    }
    printf("Total used space: %d KB / Total filesystem size: %d KB\n", fs->used_size, fs->total_size);
}

void generateStatistics(const FileSystem *fs) {
    int total_files = 0;
    int total_size = 0;
    int min_size = MAX_FILES;
    int max_size = 0;

    for (int i = 0; i < MAX_FILES; i++) {
        if (fs->files[i].in_use) {
            total_files++;
            total_size += fs->files[i].size;
            if (fs->files[i].size < min_size) min_size = fs->files[i].size;
            if (fs->files[i].size > max_size) max_size = fs->files[i].size;
        }
    }

    double average_size = (total_files > 0) ? (double)total_size / total_files : 0.0;

    printf("\nFile Statistics:\n");
    printf(" - Total files: %d\n", total_files);
    printf(" - Total size: %d KB\n", total_size);
    printf(" - Average file size: %.2f KB\n", average_size);
    printf(" - Minimum file size: %d KB\n", (total_files > 0) ? min_size : 0);
    printf(" - Maximum file size: %d KB\n", (total_files > 0) ? max_size : 0);
}

int main() {
    FileSystem fs;
    initializeFileSystem(&fs);

    createFile(&fs, "file1.txt", 200);
    createFile(&fs, "file2.txt", 300);
    createFile(&fs, "file3.txt", 150);
    listFiles(&fs);
    
    generateStatistics(&fs);

    deleteFile(&fs, "file2.txt");
    listFiles(&fs);
    
    generateStatistics(&fs);

    createFile(&fs, "file4.txt", 500);
    listFiles(&fs);
    
    generateStatistics(&fs);

    return 0;
}