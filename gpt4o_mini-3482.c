//GPT-4o-mini DATASET v1.0 Category: File system simulation ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILES 100
#define FILE_NAME_LENGTH 50
#define FILE_CONTENT_LENGTH 256

typedef struct {
    char name[FILE_NAME_LENGTH];
    char content[FILE_CONTENT_LENGTH];
    int is_open;
} File;

typedef struct {
    File files[MAX_FILES];
    int file_count;
} FileSystem;

void initialize(FileSystem *fs) {
    fs->file_count = 0;
}

void create_file(FileSystem *fs, const char *name) {
    if (fs->file_count >= MAX_FILES) {
        printf("File system is full! Cannot create more files.\n");
        return;
    }
    for (int i = 0; i < fs->file_count; i++) {
        if (strcmp(fs->files[i].name, name) == 0) {
            printf("File %s already exists!\n", name);
            return;
        }
    }
    strcpy(fs->files[fs->file_count].name, name);
    fs->files[fs->file_count].content[0] = '\0';  // Initialize with empty content
    fs->files[fs->file_count].is_open = 0;        // File is initially closed
    fs->file_count++;
    printf("File %s created successfully.\n", name);
}

void write_file(FileSystem *fs, const char *name, const char *data) {
    for (int i = 0; i < fs->file_count; i++) {
        if (strcmp(fs->files[i].name, name) == 0) {
            if (fs->files[i].is_open) {
                snprintf(fs->files[i].content, FILE_CONTENT_LENGTH, "%s", data);
                printf("Data written to file %s successfully.\n", name);
                return;
            } else {
                printf("File %s is not open for writing.\n", name);
                return;
            }
        }
    }
    printf("File %s not found!\n", name);
}

void read_file(FileSystem *fs, const char *name) {
    for (int i = 0; i < fs->file_count; i++) {
        if (strcmp(fs->files[i].name, name) == 0) {
            if (fs->files[i].is_open) {
                printf("Contents of file %s:\n%s\n", name, fs->files[i].content);
                return;
            } else {
                printf("File %s is not open for reading.\n", name);
                return;
            }
        }
    }
    printf("File %s not found!\n", name);
}

void open_file(FileSystem *fs, const char *name) {
    for (int i = 0; i < fs->file_count; i++) {
        if (strcmp(fs->files[i].name, name) == 0) {
            fs->files[i].is_open = 1;
            printf("File %s opened successfully.\n", name);
            return;
        }
    }
    printf("File %s not found!\n", name);
}

void close_file(FileSystem *fs, const char *name) {
    for (int i = 0; i < fs->file_count; i++) {
        if (strcmp(fs->files[i].name, name) == 0) {
            fs->files[i].is_open = 0;
            printf("File %s closed successfully.\n", name);
            return;
        }
    }
    printf("File %s not found!\n", name);
}

void delete_file(FileSystem *fs, const char *name) {
    for (int i = 0; i < fs->file_count; i++) {
        if (strcmp(fs->files[i].name, name) == 0) {
            for (int j = i; j < fs->file_count - 1; j++) {
                fs->files[j] = fs->files[j + 1];
            }
            fs->file_count--;
            printf("File %s deleted successfully.\n", name);
            return;
        }
    }
    printf("File %s not found!\n", name);
}

void list_files(FileSystem *fs) {
    if (fs->file_count == 0) {
        printf("No files in the system.\n");
        return;
    }
    printf("Files in the system:\n");
    for (int i = 0; i < fs->file_count; i++) {
        printf(" - %s (Open: %s)\n", fs->files[i].name, fs->files[i].is_open ? "Yes" : "No");
    }
}

int main() {
    FileSystem fs;
    initialize(&fs);

    create_file(&fs, "example.txt");
    open_file(&fs, "example.txt");
    write_file(&fs, "example.txt", "Hello, world!");
    read_file(&fs, "example.txt");
    close_file(&fs, "example.txt");
    list_files(&fs);
    delete_file(&fs, "example.txt");
    list_files(&fs);

    return 0;
}