//GPT-4o-mini DATASET v1.0 Category: File system simulation ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILES 100
#define FILENAME_SIZE 50
#define DIRNAME_SIZE 50

typedef struct {
    char name[FILENAME_SIZE];
    size_t size; // in bytes
} File;

typedef struct {
    char name[DIRNAME_SIZE];
    File *files[MAX_FILES];
    int file_count;
} Directory;

void create_file(Directory *dir, const char *filename, size_t size) {
    if (dir->file_count >= MAX_FILES) {
        printf("Cannot create file: Directory full.\n");
        return;
    }
    
    File *file = (File *)malloc(sizeof(File));
    strncpy(file->name, filename, FILENAME_SIZE);
    file->size = size;
    
    dir->files[dir->file_count++] = file;
    printf("File '%s' created in directory '%s'.\n", filename, dir->name);
}

void delete_file(Directory *dir, const char *filename) {
    for (int i = 0; i < dir->file_count; ++i) {
        if (strcmp(dir->files[i]->name, filename) == 0) {
            free(dir->files[i]);
            dir->files[i] = dir->files[--dir->file_count]; // Replace deleted file with last file
            printf("File '%s' deleted from directory '%s'.\n", filename, dir->name);
            return;
        }
    }
    printf("File '%s' not found in directory '%s'.\n", filename, dir->name);
}

void list_files(Directory *dir) {
    printf("Files in directory '%s':\n", dir->name);
    for (int i = 0; i < dir->file_count; ++i) {
        printf(" - %s (size: %zu bytes)\n", dir->files[i]->name, dir->files[i]->size);
    }
}

int main() {
    Directory dir;
    strncpy(dir.name, "MyDirectory", DIRNAME_SIZE);
    dir.file_count = 0;

    int option;
    char filename[FILENAME_SIZE];
    size_t filesize;

    while (1) {
        printf("\n=== File System Simulation ===\n");
        printf("1. Create File\n");
        printf("2. Delete File\n");
        printf("3. List Files\n");
        printf("4. Exit\n");
        printf("Choose an option: ");
        scanf("%d", &option);

        switch (option) {
            case 1:
                printf("Enter filename: ");
                scanf("%s", filename);
                printf("Enter file size (in bytes): ");
                scanf("%zu", &filesize);
                create_file(&dir, filename, filesize);
                break;
            case 2:
                printf("Enter filename to delete: ");
                scanf("%s", filename);
                delete_file(&dir, filename);
                break;
            case 3:
                list_files(&dir);
                break;
            case 4:
                printf("Exiting...\n");
                // Free remaining files
                for (int i = 0; i < dir.file_count; i++) {
                    free(dir.files[i]);
                }
                return 0;
            default:
                printf("Invalid option. Please try again.\n");
        }
    }

    return 0;
}