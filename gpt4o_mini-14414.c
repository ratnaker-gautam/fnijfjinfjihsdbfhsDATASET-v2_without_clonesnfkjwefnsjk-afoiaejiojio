//GPT-4o-mini DATASET v1.0 Category: File system simulation ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILES 100
#define MAX_FILENAME_LENGTH 50

typedef struct {
    char name[MAX_FILENAME_LENGTH];
    int size; // in bytes
    int is_directory; // 0 for file, 1 for directory
} File;

typedef struct {
    File files[MAX_FILES];
    int file_count;
} FileSystem;

void init_file_system(FileSystem *fs) {
    fs->file_count = 0;
}

int create_file(FileSystem *fs, const char *name, int size, int is_directory) {
    if (fs->file_count >= MAX_FILES) {
        printf("File system is full!\n");
        return -1;
    }
    if (strlen(name) >= MAX_FILENAME_LENGTH) {
        printf("Filename is too long!\n");
        return -1;
    }
    
    strcpy(fs->files[fs->file_count].name, name);
    fs->files[fs->file_count].size = size;
    fs->files[fs->file_count].is_directory = is_directory;
    fs->file_count++;
    printf("File '%s' created successfully!\n", name);
    return 0;
}

void list_files(FileSystem *fs) {
    printf("Listing files:\n");
    for (int i = 0; i < fs->file_count; i++) {
        printf("Name: %s, Size: %d bytes, Type: %s\n",
               fs->files[i].name,
               fs->files[i].size,
               fs->files[i].is_directory ? "Directory" : "File");
    }
    if (fs->file_count == 0) {
        printf("No files in the system.\n");
    }
}

int delete_file(FileSystem *fs, const char *name) {
    for (int i = 0; i < fs->file_count; i++) {
        if (strcmp(fs->files[i].name, name) == 0) {
            printf("Deleting file '%s'\n", fs->files[i].name);
            for (int j = i; j < fs->file_count - 1; j++) {
                fs->files[j] = fs->files[j + 1]; // Shift files left
            }
            fs->file_count--;
            return 0;
        }
    }
    printf("File '%s' not found!\n", name);
    return -1;
}

void free_file_system(FileSystem *fs) {
    // In a more complex system, you could free allocated memory.
    printf("Freeing file system resources.\n");
}

int main() {
    FileSystem fs;
    init_file_system(&fs);

    create_file(&fs, "example.txt", 512, 0);
    create_file(&fs, "images", 0, 1);
    create_file(&fs, "readme.md", 256, 0);
    
    list_files(&fs);
    
    delete_file(&fs, "example.txt");
    list_files(&fs);
    
    delete_file(&fs, "nonexistent.txt");
    
    free_file_system(&fs);
    
    return 0;
}