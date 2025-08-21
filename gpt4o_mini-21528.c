//GPT-4o-mini DATASET v1.0 Category: File system simulation ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILES 100
#define MAX_FILENAME_LENGTH 50
#define MAX_CONTENT_LENGTH 256

typedef struct {
    char name[MAX_FILENAME_LENGTH];
    char content[MAX_CONTENT_LENGTH];
    int is_used;
} File;

typedef struct {
    File files[MAX_FILES];
    int file_count;
} FileSystem;

void initializeFileSystem(FileSystem *fs) {
    fs->file_count = 0;
    printf("[CHEERFUL MESSAGE]: Welcome to the Happy File System! 🌟\n");
}

void createFile(FileSystem *fs, const char *filename, const char *content) {
    if (fs->file_count >= MAX_FILES) {
        printf("[ERROR]: No more space to create new files! 📂\n");
        return;
    }
    
    for (int i = 0; i < fs->file_count; i++) {
        if (strcmp(fs->files[i].name, filename) == 0) {
            printf("[ERROR]: A file with the name \"%s\" already exists! 📁\n", filename);
            return;
        }
    }

    strcpy(fs->files[fs->file_count].name, filename);
    strncpy(fs->files[fs->file_count].content, content, MAX_CONTENT_LENGTH);
    fs->files[fs->file_count].is_used = 1;
    fs->file_count++;
    
    printf("[SUCCESS]: File \"%s\" created with joyful content! 🎉\n", filename);
}

void listFiles(FileSystem *fs) {
    printf("[FILE LIST]: Here are your delightful files! 🌈\n");
    if (fs->file_count == 0) {
        printf("🤷‍♂️ No files available! Let's create some.\n");
        return;
    }
    for (int i = 0; i < fs->file_count; i++) {
        printf("  - %s\n", fs->files[i].name);
    }
}

void readFile(FileSystem *fs, const char *filename) {
    for (int i = 0; i < fs->file_count; i++) {
        if (strcmp(fs->files[i].name, filename) == 0) {
            printf("[READING FILE]: Content of \"%s\": \n%s\n", filename, fs->files[i].content);
            return;
        }
    }
    printf("[ERROR]: File \"%s\" not found! 🚫\n", filename);
}

void deleteFile(FileSystem *fs, const char *filename) {
    for (int i = 0; i < fs->file_count; i++) {
        if (strcmp(fs->files[i].name, filename) == 0) {
            fs->files[i].is_used = 0;
            printf("[SUCCESS]: File \"%s\" deleted! Bye-bye! 👋\n", filename);
            return;
        }
    }
    printf("[ERROR]: File \"%s\" not found for deletion! 😢\n", filename);
}

void saveToDisk(FileSystem *fs, const char *disk_name) {
    FILE *file = fopen(disk_name, "wb");
    if (!file) {
        printf("[ERROR]: Could not open disk file for writing! 💔\n");
        return;
    }
    fwrite(fs, sizeof(FileSystem), 1, file);
    fclose(file);
    printf("[SUCCESS]: File system saved to \"%s\"! 📀\n", disk_name);
}

void loadFromDisk(FileSystem *fs, const char *disk_name) {
    FILE *file = fopen(disk_name, "rb");
    if (!file) {
        printf("[ERROR]: Could not open disk file for reading! 😱\n");
        return;
    }
    fread(fs, sizeof(FileSystem), 1, file);
    fclose(file);
    printf("[SUCCESS]: File system loaded from \"%s\"! 🌻\n", disk_name);
}

int main() {
    FileSystem fs;
    initializeFileSystem(&fs);

    createFile(&fs, "happy.txt", "This file is filled with joy and laughter! 😄");
    createFile(&fs, "sad.txt", "Oh no! This file feels a little down. 😢");
    listFiles(&fs);
    
    readFile(&fs, "happy.txt");
    readFile(&fs, "unknown.txt");

    deleteFile(&fs, "sad.txt");
    listFiles(&fs);

    saveToDisk(&fs, "filesystem.bin");
    // Simulating reload
    FileSystem new_fs;
    initializeFileSystem(&new_fs);
    loadFromDisk(&new_fs, "filesystem.bin");
    listFiles(&new_fs);

    return 0;
}