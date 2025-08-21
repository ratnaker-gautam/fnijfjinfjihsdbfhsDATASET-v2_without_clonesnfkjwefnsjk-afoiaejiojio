//GPT-4o-mini DATASET v1.0 Category: File system simulation ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILES 100
#define MAX_FILENAME 50
#define MAX_DATA 256

typedef struct {
    char name[MAX_FILENAME];
    char data[MAX_DATA];
    int occupied;
} File;

typedef struct {
    File files[MAX_FILES];
    int count;
} FileSystem;

void initialize(FileSystem *fs) {
    fs->count = 0;
    for (int i = 0; i < MAX_FILES; i++) {
        fs->files[i].occupied = 0;
    }
}

int createFile(FileSystem *fs, const char *name, const char *data) {
    if (fs->count >= MAX_FILES) {
        printf("Warning: File system is full. Can't create more files.\n");
        return -1;
    }
    
    for (int i = 0; i < fs->count; i++) {
        if (strcmp(fs->files[i].name, name) == 0) {
            printf("File already exists!\n");
            return -1;
        }
    }

    strcpy(fs->files[fs->count].name, name);
    strncpy(fs->files[fs->count].data, data, MAX_DATA);
    fs->files[fs->count].occupied = 1;
    fs->count++;
    printf("File '%s' created with data: '%s'\n", name, data);
    return 0;
}

void readFile(FileSystem *fs, const char *name) {
    for (int i = 0; i < fs->count; i++) {
        if (strcmp(fs->files[i].name, name) == 0) {
            if (fs->files[i].occupied) {
                printf("Contents of '%s': %s\n", name, fs->files[i].data);
                return;
            }
        }
    }
    printf("File '%s' not found!\n", name);
}

int deleteFile(FileSystem *fs, const char *name) {
    for (int i = 0; i < fs->count; i++) {
        if (strcmp(fs->files[i].name, name) == 0) {
            fs->files[i].occupied = 0;
            printf("File '%s' deleted.\n", name);
            return 0;
        }
    }
    printf("File '%s' not found!\n", name);
    return -1;
}

void listFiles(FileSystem *fs) {
    printf("Listing files in the desolate wasteland...\n");
    for (int i = 0; i < fs->count; i++) {
        if (fs->files[i].occupied) {
            printf("- %s\n", fs->files[i].name);
        }
    }
}

int main() {
    FileSystem fs;
    initialize(&fs);
    
    // Post-apocalyptic interaction
    createFile(&fs, "survival_guide.txt", "Essential tips for surviving in the wasteland.");
    createFile(&fs, "rations.txt", "Food supply list: Canned Beans, Dried Fruits, Water.");
    createFile(&fs, "diary.txt", "Day 1: Found a water source. Feeling hopeful...");

    listFiles(&fs);

    readFile(&fs, "diary.txt");
    deleteFile(&fs, "rations.txt");

    listFiles(&fs);

    createFile(&fs, "map.txt", "Coordinates of the old city ruins.");
    readFile(&fs, "map.txt");

    // Attempting to create a duplicate file
    createFile(&fs, "survival_guide.txt", "Revised tips for survival under new threats.");

    // Final file listing
    printf("\nFinal file listing after various actions:\n");
    listFiles(&fs);

    return 0;
}