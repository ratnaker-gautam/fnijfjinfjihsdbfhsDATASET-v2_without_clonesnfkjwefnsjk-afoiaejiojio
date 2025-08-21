//GPT-4o-mini DATASET v1.0 Category: File system simulation ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILES 100
#define MAX_FILENAME_LEN 50

typedef struct {
    char filename[MAX_FILENAME_LEN];
    int is_used;
} File;

typedef struct {
    File files[MAX_FILES];
    int file_count;
} FileSystem;

void initialize(FileSystem *fs) {
    fs->file_count = 0;
    for(int i = 0; i < MAX_FILES; i++) {
        fs->files[i].is_used = 0;
    }
}

void create_file(FileSystem *fs, const char *filename) {
    if (fs->file_count >= MAX_FILES) {
        printf("Error: Maximum file limit reached.\n");
        return;
    }
    for (int i = 0; i < fs->file_count; i++) {
        if (strcmp(fs->files[i].filename, filename) == 0) {
            printf("Error: File already exists.\n");
            return;
        }
    }
    strcpy(fs->files[fs->file_count].filename, filename);
    fs->files[fs->file_count].is_used = 1;
    fs->file_count++;
    printf("File '%s' created successfully.\n", filename);
}

void delete_file(FileSystem *fs, const char *filename) {
    for (int i = 0; i < fs->file_count; i++) {
        if (strcmp(fs->files[i].filename, filename) == 0) {
            fs->files[i].is_used = 0;
            printf("File '%s' deleted successfully.\n", filename);
            return;
        }
    }
    printf("Error: File '%s' not found.\n", filename);
}

void list_files(FileSystem *fs) {
    printf("Listing files:\n");
    for (int i = 0; i < fs->file_count; i++) {
        if (fs->files[i].is_used) {
            printf("- %s\n", fs->files[i].filename);
        }
    }
}

void command_prompt(FileSystem *fs) {
    char command[100];
    char filename[MAX_FILENAME_LEN];

    while (1) {
        printf("fs> ");
        fgets(command, sizeof(command), stdin);
        command[strcspn(command, "\n")] = 0; // Remove newline character

        if (strcmp(command, "exit") == 0) {
            printf("Exiting file system simulation.\n");
            break;
        } else if (sscanf(command, "create %s", filename) == 1) {
            create_file(fs, filename);
        } else if (sscanf(command, "delete %s", filename) == 1) {
            delete_file(fs, filename);
        } else if (strcmp(command, "list") == 0) {
            list_files(fs);
        } else {
            printf("Unknown command: %s\n", command);
        }
    }
}

int main() {
    FileSystem fs;
    initialize(&fs);
    command_prompt(&fs);
    return 0;
}