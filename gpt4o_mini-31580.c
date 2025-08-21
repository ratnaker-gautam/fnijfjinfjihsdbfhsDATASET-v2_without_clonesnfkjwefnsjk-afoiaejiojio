//GPT-4o-mini DATASET v1.0 Category: File system simulation ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILES 10
#define FILENAME_LENGTH 50
#define FILE_CONTENT_LENGTH 256

typedef struct {
    char name[FILENAME_LENGTH];
    char content[FILE_CONTENT_LENGTH];
    int is_open;
} File;

typedef struct {
    File files[MAX_FILES];
    int file_count;
} FileSystem;

void initialize_file_system(FileSystem *fs) {
    fs->file_count = 0;
    for (int i = 0; i < MAX_FILES; i++) {
        fs->files[i].is_open = 0;
    }
}

int create_file(FileSystem *fs, const char *name) {
    if (fs->file_count >= MAX_FILES) {
        printf("File system is full, cannot create new file.\n");
        return -1;
    }
    strncpy(fs->files[fs->file_count].name, name, FILENAME_LENGTH);
    fs->files[fs->file_count].name[FILENAME_LENGTH - 1] = '\0'; // Ensure null termination
    fs->files[fs->file_count].is_open = 0;
    fs->file_count++;
    printf("File '%s' created successfully.\n", name);
    return 0;
}

int write_file(FileSystem *fs, const char *name, const char *content) {
    for (int i = 0; i < fs->file_count; i++) {
        if (strcmp(fs->files[i].name, name) == 0) {
            strncpy(fs->files[i].content, content, FILE_CONTENT_LENGTH);
            fs->files[i].content[FILE_CONTENT_LENGTH - 1] = '\0'; // Ensure null termination
            fs->files[i].is_open = 1;
            printf("Written to file '%s': %s\n", name, content);
            return 0;
        }
    }
    printf("File '%s' not found.\n", name);
    return -1;
}

int read_file(FileSystem *fs, const char *name) {
    for (int i = 0; i < fs->file_count; i++) {
        if (strcmp(fs->files[i].name, name) == 0) {
            if (fs->files[i].is_open) {
                printf("Reading from file '%s': %s\n", name, fs->files[i].content);
                return 0;
            } else {
                printf("File '%s' is not open for reading.\n", name);
                return -1;
            }
        }
    }
    printf("File '%s' not found.\n", name);
    return -1;
}

int delete_file(FileSystem *fs, const char *name) {
    for (int i = 0; i < fs->file_count; i++) {
        if (strcmp(fs->files[i].name, name) == 0) {
            for (int j = i; j < fs->file_count - 1; j++) {
                fs->files[j] = fs->files[j + 1]; // Shift files left
            }
            fs->file_count--;
            printf("File '%s' deleted successfully.\n", name);
            return 0;
        }
    }
    printf("File '%s' not found, deletion failed.\n", name);
    return -1;
}

void display_files(FileSystem *fs) {
    printf("Current files in the system:\n");
    for (int i = 0; i < fs->file_count; i++) {
        printf(" - %s (open: %s)\n", fs->files[i].name, fs->files[i].is_open ? "yes" : "no");
    }
}

int main() {
    FileSystem fs;
    initialize_file_system(&fs);

    create_file(&fs, "example.txt");
    create_file(&fs, "notes.txt");
    display_files(&fs);

    write_file(&fs, "example.txt", "This is an example file.");
    write_file(&fs, "notes.txt", "These are my notes.");
    read_file(&fs, "example.txt");
    read_file(&fs, "notes.txt");

    delete_file(&fs, "example.txt");
    display_files(&fs);

    return 0;
}