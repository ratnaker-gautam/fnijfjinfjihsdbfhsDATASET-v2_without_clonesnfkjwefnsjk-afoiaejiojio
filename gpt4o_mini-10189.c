//GPT-4o-mini DATASET v1.0 Category: File system simulation ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_FILES 100
#define MAX_FILENAME_LENGTH 50
#define BUFFER_SIZE 1024

typedef struct {
    char name[MAX_FILENAME_LENGTH];
    char content[BUFFER_SIZE];
    bool is_open;
} File;

typedef struct {
    File files[MAX_FILES];
    int file_count;
} FileSystem;

void initialize(FileSystem *fs) {
    fs->file_count = 0;
    for (int i = 0; i < MAX_FILES; i++) {
        fs->files[i].is_open = false;
    }
}

void create_file(FileSystem *fs, const char *filename) {
    if (fs->file_count >= MAX_FILES) {
        printf("File limit reached!\n");
        return;
    }
    strncpy(fs->files[fs->file_count].name, filename, MAX_FILENAME_LENGTH);
    fs->files[fs->file_count].content[0] = '\0'; // Initialize with empty content
    fs->files[fs->file_count].is_open = false;
    fs->file_count++;
    printf("File '%s' created.\n", filename);
}

void delete_file(FileSystem *fs, const char *filename) {
    for (int i = 0; i < fs->file_count; i++) {
        if (strcmp(fs->files[i].name, filename) == 0) {
            for (int j = i; j < fs->file_count - 1; j++) {
                fs->files[j] = fs->files[j + 1];
            }
            fs->file_count--;
            printf("File '%s' deleted.\n", filename);
            return;
        }
    }
    printf("File '%s' not found.\n", filename);
}

File* open_file(FileSystem *fs, const char *filename) {
    for (int i = 0; i < fs->file_count; i++) {
        if (strcmp(fs->files[i].name, filename) == 0) {
            fs->files[i].is_open = true;
            printf("File '%s' opened.\n", filename);
            return &fs->files[i];
        }
    }
    printf("File '%s' not found.\n", filename);
    return NULL;
}

void close_file(File *file) {
    if (file != NULL && file->is_open) {
        file->is_open = false;
        printf("File '%s' closed.\n", file->name);
    }
}

void write_to_file(File *file, const char *data) {
    if (file != NULL && file->is_open) {
        strncat(file->content, data, BUFFER_SIZE - strlen(file->content) - 1);
        printf("Written to file '%s': %s\n", file->name, data);
    } else {
        printf("File not open or does not exist.\n");
    }
}

void read_file(File *file) {
    if (file != NULL && file->is_open) {
        printf("Content of file '%s':\n%s\n", file->name, file->content);
    } else {
        printf("File not open or does not exist.\n");
    }
}

void list_files(FileSystem *fs) {
    printf("Listing all files in the system:\n");
    for (int i = 0; i < fs->file_count; i++) {
        printf("- %s (%s)\n", fs->files[i].name, fs->files[i].is_open ? "Open" : "Closed");
    }
}

int main() {
    FileSystem fs;
    initialize(&fs);

    create_file(&fs, "file1.txt");
    create_file(&fs, "document.docx");
    create_file(&fs, "image.png");

    list_files(&fs);

    File *file1 = open_file(&fs, "file1.txt");
    write_to_file(file1, "Hello, World!");
    read_file(file1);
    close_file(file1);

    File *doc = open_file(&fs, "document.docx");
    write_to_file(doc, "This is a document.");
    read_file(doc);
    close_file(doc);

    delete_file(&fs, "image.png");
    list_files(&fs);

    return 0;
}