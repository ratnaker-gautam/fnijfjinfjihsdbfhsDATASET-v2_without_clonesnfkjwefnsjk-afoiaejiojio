//GPT-4o-mini DATASET v1.0 Category: File system simulation ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILES 50
#define MAX_FILENAME_LENGTH 20
#define MAX_FILESIZE 1024

typedef struct {
    char name[MAX_FILENAME_LENGTH];
    char content[MAX_FILESIZE];
    int size;
} File;

typedef struct {
    char name[MAX_FILENAME_LENGTH];
    File files[MAX_FILES];
    int file_count;
} Directory;

void create_file(Directory *dir) {
    if (dir->file_count >= MAX_FILES) {
        printf("Directory is full! Can't create more files.\n");
        return;
    }
    File *file = &dir->files[dir->file_count];
    printf("Enter file name (max %d characters): ", MAX_FILENAME_LENGTH - 1);
    scanf("%s", file->name);
    
    printf("Enter file content (max %d characters): ", MAX_FILESIZE - 1);
    scanf(" %[^\n]%*c", file->content);
    
    file->size = strlen(file->content);
    dir->file_count++;
    printf("File '%s' created successfully, size: %d bytes.\n", file->name, file->size);
}

void read_file(Directory *dir) {
    char filename[MAX_FILENAME_LENGTH];
    printf("Enter the file name to read: ");
    scanf("%s", filename);

    for (int i = 0; i < dir->file_count; i++) {
        if (strcmp(dir->files[i].name, filename) == 0) {
            printf("Reading file '%s':\n%s\n", dir->files[i].name, dir->files[i].content);
            return;
        }
    }
    printf("File '%s' not found in directory.\n", filename);
}

void delete_file(Directory *dir) {
    char filename[MAX_FILENAME_LENGTH];
    printf("Enter the file name to delete: ");
    scanf("%s", filename);

    for (int i = 0; i < dir->file_count; i++) {
        if (strcmp(dir->files[i].name, filename) == 0) {
            for (int j = i; j < dir->file_count - 1; j++) {
                dir->files[j] = dir->files[j + 1];
            }
            dir->file_count--;
            printf("File '%s' deleted successfully.\n", filename);
            return;
        }
    }
    printf("File '%s' not found in directory.\n", filename);
}

void list_files(Directory *dir) {
    printf("Files in directory '%s':\n", dir->name);
    for (int i = 0; i < dir->file_count; i++) {
        printf(" - %s (%d bytes)\n", dir->files[i].name, dir->files[i].size);
    }
}

int main() {
    Directory my_directory;
    strcpy(my_directory.name, "My_Directory");
    my_directory.file_count = 0;

    int choice = 0;
    while (1) {
        printf("\n--- File System Simulation ---\n");
        printf("1. Create a file\n");
        printf("2. Read a file\n");
        printf("3. Delete a file\n");
        printf("4. List all files\n");
        printf("5. Exit\n");
        printf("Choose an action: ");
        scanf("%d", &choice);
        
        switch (choice) {
            case 1:
                create_file(&my_directory);
                break;
            case 2:
                read_file(&my_directory);
                break;
            case 3:
                delete_file(&my_directory);
                break;
            case 4:
                list_files(&my_directory);
                break;
            case 5:
                printf("Exiting the file system simulation. Goodbye!\n");
                exit(0);
            default:
                printf("Invalid choice! Please select a valid option.\n");
        }
    }

    return 0;
}